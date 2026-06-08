#ifndef BOARD_INFO_H
#define BOARD_INFO_H

#include "esp_system.h"

// Structure to hold board information
typedef struct {
    char chip_model[32];
    char chip_revision[16];
    uint8_t cpu_cores;
    uint32_t flash_size_mb;
    uint32_t free_heap_kb;
    uint32_t total_heap_kb;
    uint32_t psram_size_mb;
    bool wifi_available;
    bool bluetooth_available;
    bool psram_detected;
    char wifi_mac[18];
    char bt_mac[18];
    char idf_version[32];
    uint16_t gpio_count;
    uint8_t adc_channels;
    uint8_t spi_peripherals;
    uint8_t i2c_peripherals;
    uint8_t uart_peripherals;
} board_info_t;

/**
 * @brief Detect and gather comprehensive board information
 * @param info Pointer to board_info_t structure to fill
 * @return ESP_OK on success
 */
esp_err_t detect_board_info(board_info_t *info);

/**
 * @brief Print board information to console with detailed formatting
 * @param info Pointer to board_info_t structure containing board data
 */
void print_board_info(const board_info_t *info);

/**
 * @brief Generate markdown documentation for the board
 * @param info Pointer to board_info_t structure containing board data
 * @param filename Output filename for markdown documentation
 * @return ESP_OK on success
 */
esp_err_t generate_board_documentation(const board_info_t *info, const char *filename);

#endif // BOARD_INFO_H