#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "board_info.h"
#include "gpio_config.h"
#include <math.h>

static const char *TAG = "GAMEBOARD";

void ws2812b_demo_task(void *pvParameters)
{
    ESP_LOGI(TAG, "Starting WS2812B demo on 64-LED strip");
    
    // Initialize WS2812B
    if (ws2812b_init() != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize WS2812B");
        vTaskDelete(NULL);
        return;
    }
    
    // Clear all LEDs first
    ws2812b_clear();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    
    int demo_step = 0;
    
    while (1) {
        switch (demo_step % 3) {
            case 0: {
                // Simple test: First 3 LEDs red, green, blue
                ESP_LOGI(TAG, "Demo: RGB test - First 3 LEDs");
                ws2812b_clear();
                ws2812b_set_led(0, rgb_color(50, 0, 0));   // Dim red
                ws2812b_set_led(1, rgb_color(0, 50, 0));   // Dim green
                ws2812b_set_led(2, rgb_color(0, 0, 50));   // Dim blue
                ws2812b_update();
                vTaskDelay(2000 / portTICK_PERIOD_MS);
                break;
            }
            
            case 1: {
                // All LEDs same color test
                ESP_LOGI(TAG, "Demo: All LEDs dim white");
                ws2812b_set_all_leds(rgb_color(20, 20, 20)); // Very dim white
                ws2812b_update();
                vTaskDelay(2000 / portTICK_PERIOD_MS);
                break;
            }
            
            case 2: {
                // Moving dot test
                ESP_LOGI(TAG, "Demo: Moving red dot");
                for (int i = 0; i < 10; i++) { // Only first 10 LEDs for testing
                    ws2812b_clear();
                    ws2812b_set_led(i, rgb_color(30, 0, 0)); // Dim red
                    ws2812b_update();
                    vTaskDelay(200 / portTICK_PERIOD_MS);
                }
                break;
            }
        }
        
        demo_step++;
        ws2812b_clear();
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "ESP32 GameBoard Project Starting...");
    ESP_LOGI(TAG, "ESP32-D0WD-V3 with WS2812B-64 LED Strip\n");
    
    // Detect board information
    board_info_t board_info;
    esp_err_t ret = detect_board_info(&board_info);
    
    if (ret == ESP_OK) {
        // Print detailed board information to console
        print_board_info(&board_info);
        
        // Generate documentation
        generate_board_documentation(&board_info, "gameboard.md");
        
        ESP_LOGI(TAG, "\nBoard detection complete!");
        ESP_LOGI(TAG, "Starting WS2812B LED strip demo on GPIO %d", WS2812B_DATA_PIN);
        ESP_LOGI(TAG, "LED Count: %d LEDs\n", WS2812B_LED_COUNT);
        
        // Create WS2812B demo task
        xTaskCreate(ws2812b_demo_task, "ws2812b_demo", 4096, NULL, 5, NULL);
        
        // Main monitoring loop
        int loop_count = 0;
        while (1) {
            loop_count++;
            ESP_LOGI(TAG, "System running - Loop %d | Free heap: %lu KB", 
                     loop_count, esp_get_free_heap_size() / 1024);
            
            vTaskDelay(30000 / portTICK_PERIOD_MS);  // Status update every 30 seconds
        }
    } else {
        ESP_LOGE(TAG, "Failed to detect board information!");
        while (1) {
            vTaskDelay(1000 / portTICK_PERIOD_MS);
        }
    }
}