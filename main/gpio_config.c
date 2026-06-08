#include "gpio_config.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>

static const char *TAG = "WS2812B";

// LED buffer to store color data
static rgb_color_t led_buffer[WS2812B_LED_COUNT];
static rmt_item32_t rmt_items[WS2812B_LED_COUNT * 24 + 1]; // 24 bits per LED + reset

// RMT timing configuration
static rmt_config_t rmt_cfg = {
    .rmt_mode = RMT_MODE_TX,
    .channel = WS2812B_RMT_CHANNEL,
    .gpio_num = WS2812B_DATA_PIN,
    .clk_div = 4, // 80MHz / 4 = 20MHz (50ns per tick)
    .mem_block_num = 8, // Use more memory blocks for better performance
    .tx_config = {
        .loop_en = false,
        .carrier_en = false,
        .idle_output_en = true,
        .idle_level = RMT_IDLE_LEVEL_LOW,
    }
};

esp_err_t ws2812b_init(void)
{
    ESP_LOGI(TAG, "Initializing WS2812B LED strip with %d LEDs on GPIO %d", 
             WS2812B_LED_COUNT, WS2812B_DATA_PIN);
    
    // Configure RMT
    esp_err_t ret = rmt_config(&rmt_cfg);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure RMT: %s", esp_err_to_name(ret));
        return ret;
    }
    
    ret = rmt_driver_install(rmt_cfg.channel, 0, 0);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to install RMT driver: %s", esp_err_to_name(ret));
        return ret;
    }
    
    // Clear all LEDs initially
    memset(led_buffer, 0, sizeof(led_buffer));
    
    ESP_LOGI(TAG, "WS2812B initialized successfully");
    return ESP_OK;
}

// Convert timing to RMT ticks (80MHz APB clock, divider 4 = 20MHz = 50ns per tick)
#define RMT_TICK_NS 50

// WS2812B timing specifications in ticks (more precise values)
#define WS2812B_T0H_TICKS 8   // 0.4us = 400ns / 50ns = 8 ticks
#define WS2812B_T0L_TICKS 17  // 0.85us = 850ns / 50ns = 17 ticks  
#define WS2812B_T1H_TICKS 16  // 0.8us = 800ns / 50ns = 16 ticks
#define WS2812B_T1L_TICKS 9   // 0.45us = 450ns / 50ns = 9 ticks
#define WS2812B_RESET_TICKS 1000 // 50us = 50000ns / 50ns = 1000 ticks

static void ws2812b_encode_bit(rmt_item32_t* item, uint8_t bit)
{
    if (bit) {
        // Bit 1: High for 0.8µs, Low for 0.45µs
        item->level0 = 1;
        item->duration0 = WS2812B_T1H_TICKS;
        item->level1 = 0;
        item->duration1 = WS2812B_T1L_TICKS;
    } else {
        // Bit 0: High for 0.4µs, Low for 0.85µs
        item->level0 = 1;
        item->duration0 = WS2812B_T0H_TICKS;
        item->level1 = 0;
        item->duration1 = WS2812B_T0L_TICKS;
    }
}

esp_err_t ws2812b_set_led(uint16_t led_index, rgb_color_t color)
{
    if (led_index >= WS2812B_LED_COUNT) {
        ESP_LOGE(TAG, "LED index %d out of range (max %d)", led_index, WS2812B_LED_COUNT - 1);
        return ESP_ERR_INVALID_ARG;
    }
    
    led_buffer[led_index] = color;
    return ESP_OK;
}

esp_err_t ws2812b_set_all_leds(rgb_color_t color)
{
    for (int i = 0; i < WS2812B_LED_COUNT; i++) {
        led_buffer[i] = color;
    }
    return ESP_OK;
}

esp_err_t ws2812b_update(void)
{
    int item_idx = 0;
    
    // Encode all LED data
    for (int led = 0; led < WS2812B_LED_COUNT; led++) {
        // WS2812B expects GRB format, not RGB
        uint8_t green = led_buffer[led].green;
        uint8_t red = led_buffer[led].red;
        uint8_t blue = led_buffer[led].blue;
        
        // Encode Green (8 bits, MSB first)
        for (int bit = 7; bit >= 0; bit--) {
            ws2812b_encode_bit(&rmt_items[item_idx++], (green >> bit) & 1);
        }
        
        // Encode Red (8 bits, MSB first)
        for (int bit = 7; bit >= 0; bit--) {
            ws2812b_encode_bit(&rmt_items[item_idx++], (red >> bit) & 1);
        }
        
        // Encode Blue (8 bits, MSB first)
        for (int bit = 7; bit >= 0; bit--) {
            ws2812b_encode_bit(&rmt_items[item_idx++], (blue >> bit) & 1);
        }
    }
    
    // Add reset pulse (low for 50µs) - critical for proper operation
    rmt_items[item_idx].level0 = 0;
    rmt_items[item_idx].duration0 = WS2812B_RESET_TICKS;
    rmt_items[item_idx].level1 = 0;
    rmt_items[item_idx].duration1 = 0;
    item_idx++;
    
    // Send data via RMT and wait for completion
    esp_err_t ret = rmt_write_items(rmt_cfg.channel, rmt_items, item_idx, true);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to write RMT items: %s", esp_err_to_name(ret));
        return ret;
    }
    
    // Wait for transmission to complete
    ret = rmt_wait_tx_done(rmt_cfg.channel, pdMS_TO_TICKS(100));
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "RMT transmission timeout: %s", esp_err_to_name(ret));
    }
    
    return ret;
}

esp_err_t ws2812b_clear(void)
{
    rgb_color_t black = {0, 0, 0};  // .red=0, .green=0, .blue=0
    ws2812b_set_all_leds(black);
    return ws2812b_update();
}

rgb_color_t rgb_color(uint8_t r, uint8_t g, uint8_t b)
{
    rgb_color_t color = {r, g, b};  // .red, .green, .blue fields
    return color;
}