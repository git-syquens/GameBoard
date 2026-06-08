#include "board_info.h"
#include "esp_log.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_mac.h"
#include "soc/soc_caps.h"
#include <string.h>
#include <stdio.h>

// Conditionally include PSRAM functions
#if CONFIG_SPIRAM_SUPPORT || CONFIG_ESP32S3_SPIRAM_SUPPORT || CONFIG_ESP32S2_SPIRAM_SUPPORT
#include "esp_psram.h"
#define PSRAM_AVAILABLE 1
#else
#define PSRAM_AVAILABLE 0
#endif

static const char *TAG = "BOARD_INFO";

esp_err_t detect_board_info(board_info_t *info)
{
    if (info == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    // Clear the structure
    memset(info, 0, sizeof(board_info_t));

    // Get chip information
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    
    // Chip model and revision
    strncpy(info->chip_model, CONFIG_IDF_TARGET, sizeof(info->chip_model) - 1);
    snprintf(info->chip_revision, sizeof(info->chip_revision), "v%d.%d", 
             chip_info.revision / 100, chip_info.revision % 100);
    info->cpu_cores = chip_info.cores;

    // Memory information
    uint32_t flash_size;
    esp_flash_get_size(NULL, &flash_size);
    info->flash_size_mb = flash_size / (1024 * 1024);
    info->free_heap_kb = esp_get_free_heap_size() / 1024;
    info->total_heap_kb = info->free_heap_kb; // Approximate for now

    // PSRAM detection - only if PSRAM support is compiled in
#if PSRAM_AVAILABLE
    info->psram_detected = esp_psram_is_initialized();
    if (info->psram_detected) {
        info->psram_size_mb = esp_psram_get_size() / (1024 * 1024);
    }
#else
    info->psram_detected = false;
    info->psram_size_mb = 0;
#endif

    // Features
    info->wifi_available = (chip_info.features & CHIP_FEATURE_WIFI_BGN) != 0;
    info->bluetooth_available = (chip_info.features & CHIP_FEATURE_BT) != 0 || 
                                (chip_info.features & CHIP_FEATURE_BLE) != 0;

    // MAC addresses
    uint8_t mac_addr[6];
    esp_err_t mac_ret;
    
    mac_ret = esp_read_mac(mac_addr, ESP_MAC_WIFI_STA);
    if (mac_ret == ESP_OK) {
        snprintf(info->wifi_mac, sizeof(info->wifi_mac), "%02x:%02x:%02x:%02x:%02x:%02x",
                 mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
    } else {
        strncpy(info->wifi_mac, "N/A", sizeof(info->wifi_mac) - 1);
    }

    if (info->bluetooth_available) {
        mac_ret = esp_read_mac(mac_addr, ESP_MAC_BT);
        if (mac_ret == ESP_OK) {
            snprintf(info->bt_mac, sizeof(info->bt_mac), "%02x:%02x:%02x:%02x:%02x:%02x",
                     mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
        } else {
            strncpy(info->bt_mac, "N/A", sizeof(info->bt_mac) - 1);
        }
    } else {
        strncpy(info->bt_mac, "N/A", sizeof(info->bt_mac) - 1);
    }

    // ESP-IDF version
    strncpy(info->idf_version, esp_get_idf_version(), sizeof(info->idf_version) - 1);

    // SOC capabilities
    #ifdef SOC_GPIO_PIN_COUNT
    info->gpio_count = SOC_GPIO_PIN_COUNT;
    #endif
    #ifdef SOC_ADC_CHANNEL_NUM
    info->adc_channels = SOC_ADC_CHANNEL_NUM(0) + SOC_ADC_CHANNEL_NUM(1);
    #endif
    #ifdef SOC_SPI_PERIPH_NUM
    info->spi_peripherals = SOC_SPI_PERIPH_NUM;
    #endif
    #ifdef SOC_I2C_NUM
    info->i2c_peripherals = SOC_I2C_NUM;
    #endif
    #ifdef SOC_UART_NUM
    info->uart_peripherals = SOC_UART_NUM;
    #endif

    return ESP_OK;
}

void print_board_info(const board_info_t *info)
{
    ESP_LOGI(TAG, "=== ESP32 Development Board Information ===");
    ESP_LOGI(TAG, "Chip Model: %s", info->chip_model);
    ESP_LOGI(TAG, "Chip Revision: %s", info->chip_revision);
    ESP_LOGI(TAG, "CPU Cores: %d", info->cpu_cores);
    ESP_LOGI(TAG, "Flash Size: %lu MB", info->flash_size_mb);
    ESP_LOGI(TAG, "Free Heap: %lu KB", info->free_heap_kb);
    
    if (info->psram_detected) {
        ESP_LOGI(TAG, "PSRAM: %lu MB detected", info->psram_size_mb);
    } else {
        ESP_LOGI(TAG, "PSRAM: Not detected");
    }
    
    ESP_LOGI(TAG, "=== Connectivity Features ===");
    ESP_LOGI(TAG, "WiFi: %s", info->wifi_available ? "Available" : "Not available");
    ESP_LOGI(TAG, "Bluetooth: %s", info->bluetooth_available ? "Available" : "Not available");
    
    ESP_LOGI(TAG, "WiFi MAC: %s", info->wifi_mac);
    if (info->bluetooth_available) {
        ESP_LOGI(TAG, "Bluetooth MAC: %s", info->bt_mac);
    }
    
    ESP_LOGI(TAG, "=== System Information ===");
    ESP_LOGI(TAG, "ESP-IDF Version: %s", info->idf_version);
    ESP_LOGI(TAG, "GPIO Pins: %d", info->gpio_count);
    ESP_LOGI(TAG, "ADC Channels: %d", info->adc_channels);
    ESP_LOGI(TAG, "SPI Peripherals: %d", info->spi_peripherals);
    ESP_LOGI(TAG, "I2C Peripherals: %d", info->i2c_peripherals);
    ESP_LOGI(TAG, "UART Peripherals: %d", info->uart_peripherals);
    ESP_LOGI(TAG, "=== Board Detection Complete ===");
}

esp_err_t generate_board_documentation(const board_info_t *info, const char *filename)
{
    // For now, just log that we would generate documentation
    // In a real filesystem implementation, this would write to a file
    ESP_LOGI(TAG, "=== Generating Board Documentation ===");
    ESP_LOGI(TAG, "Target file: %s", filename);
    
    // Simulate markdown generation by logging the content
    ESP_LOGI(TAG, "# ESP32 GameBoard Documentation");
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "## Hardware Specifications");
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "- **Chip**: %s %s", info->chip_model, info->chip_revision);
    ESP_LOGI(TAG, "- **CPU Cores**: %d", info->cpu_cores);
    ESP_LOGI(TAG, "- **Flash Memory**: %lu MB", info->flash_size_mb);
    ESP_LOGI(TAG, "- **RAM**: ~%lu KB available", info->free_heap_kb);
    
    if (info->psram_detected) {
        ESP_LOGI(TAG, "- **PSRAM**: %lu MB", info->psram_size_mb);
    }
    
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "## Connectivity");
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "- **WiFi**: %s", info->wifi_available ? "✅ Available" : "❌ Not available");
    ESP_LOGI(TAG, "- **Bluetooth**: %s", info->bluetooth_available ? "✅ Available" : "❌ Not available");
    ESP_LOGI(TAG, "- **WiFi MAC**: `%s`", info->wifi_mac);
    
    if (info->bluetooth_available) {
        ESP_LOGI(TAG, "- **Bluetooth MAC**: `%s`", info->bt_mac);
    }
    
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "## Peripheral Capabilities");
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "- **GPIO Pins**: %d", info->gpio_count);
    ESP_LOGI(TAG, "- **ADC Channels**: %d", info->adc_channels);
    ESP_LOGI(TAG, "- **SPI Controllers**: %d", info->spi_peripherals);
    ESP_LOGI(TAG, "- **I2C Controllers**: %d", info->i2c_peripherals);
    ESP_LOGI(TAG, "- **UART Controllers**: %d", info->uart_peripherals);
    
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "## Development Environment");
    ESP_LOGI(TAG, "");
    ESP_LOGI(TAG, "- **ESP-IDF Version**: %s", info->idf_version);
    ESP_LOGI(TAG, "- **Project**: GameBoard");
    ESP_LOGI(TAG, "- **Target**: Full ESP32 Development Board");
    
    ESP_LOGI(TAG, "=== Documentation generation complete ===");
    
    return ESP_OK;
}