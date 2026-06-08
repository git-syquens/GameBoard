#ifndef GPIO_CONFIG_H
#define GPIO_CONFIG_H

#include "driver/gpio.h"
#include "driver/rmt.h"

// WS2812B Configuration for ESP32-D0WD-V3
#define WS2812B_DATA_PIN        GPIO_NUM_4    // Data pin for WS2812B strip
#define WS2812B_LED_COUNT       64            // Number of LEDs in strip
#define WS2812B_RMT_CHANNEL     RMT_CHANNEL_0 // RMT channel for precise timing

// WS2812B timing parameters (in microseconds)
#define WS2812B_T0H_US          0.4f    // 0 code, high voltage time
#define WS2812B_T0L_US          0.85f   // 0 code, low voltage time
#define WS2812B_T1H_US          0.8f    // 1 code, high voltage time
#define WS2812B_T1L_US          0.45f   // 1 code, low voltage time
#define WS2812B_RESET_US        50.0f   // Reset code, low voltage time

// RGB Color structure
typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} rgb_color_t;

/**
 * @brief Initialize WS2812B LED strip
 * @return ESP_OK on success
 */
esp_err_t ws2812b_init(void);

/**
 * @brief Set color of a single LED
 * @param led_index Index of LED (0 to WS2812B_LED_COUNT-1)
 * @param color RGB color to set
 * @return ESP_OK on success
 */
esp_err_t ws2812b_set_led(uint16_t led_index, rgb_color_t color);

/**
 * @brief Set color of all LEDs
 * @param color RGB color to set for all LEDs
 * @return ESP_OK on success
 */
esp_err_t ws2812b_set_all_leds(rgb_color_t color);

/**
 * @brief Update the LED strip (send data)
 * @return ESP_OK on success
 */
esp_err_t ws2812b_update(void);

/**
 * @brief Clear all LEDs (turn off)
 * @return ESP_OK on success
 */
esp_err_t ws2812b_clear(void);

/**
 * @brief Create RGB color
 * @param r Red component (0-255)
 * @param g Green component (0-255)
 * @param b Blue component (0-255)
 * @return RGB color structure
 */
rgb_color_t rgb_color(uint8_t r, uint8_t g, uint8_t b);

#endif // GPIO_CONFIG_H