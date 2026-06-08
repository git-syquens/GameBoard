# ESP32-D0WD-V3 GameBoard Project

An ESP-IDF project for ESP32-D0WD-V3 development board with comprehensive board detection and documentation.

## Hardware Information

- **Target Chip**: ESP32-D0WD-V3 (revision v3.1)
- **Features**: WiFi, BT, Dual Core, 240MHz, VRef calibration in efuse
- **Flash**: 2MB
- **Crystal**: 40MHz
- **MAC Address**: 80:f3:da:a9:80:6c

## Prerequisites

1. **ESP-IDF Installation Required**
   - ESP-IDF v5.0 or later (recommended v5.5)
   - ESP-IDF tools installed and environment configured

2. **Quick Setup for ESP32**
   ```bash
   # Activate ESP-IDF environment
   # In ESP-IDF PowerShell or after running export script
   
   # Set target for ESP32
   idf.py set-target esp32
   
   # Build project
   idf.py build
   
   # Flash to device (use lower baud rate if upload fails)
   idf.py -p COMX -b 115200 flash monitor
   ```

## Troubleshooting Flash Issues

If you encounter esptool errors like "Invalid (unsupported) command 0x7":

1. **Use lower baud rate**: `-b 115200` instead of default 460800
2. **Try different reset sequence**: `--before no_reset --after hard_reset`
3. **Check connections**: Ensure USB cable supports data transfer
4. **Reset board manually**: Press EN/RESET button before flashing

## Project Features

- **Automatic Board Detection**: Identifies chip model, memory, and capabilities
- **Comprehensive Logging**: Detailed board information via serial output
- **Documentation Generation**: Auto-generates gameboard.md with detected specs
- **Real-time Monitoring**: Continuous system health and memory monitoring
We encourage the users to use the example as a template for the new projects.
A recommended way is to follow the instructions on a [docs page](https://docs.espressif.com/projects/esp-idf/en/latest/api-guides/build-system.html#start-a-new-project).

## Example folder contents

The project **sample_project** contains one source file in C language [main.c](main/main.c). The file is located in folder [main](main).

ESP-IDF projects are built using CMake. The project build configuration is contained in `CMakeLists.txt`
files that provide set of directives and instructions describing the project's source files and targets
(executable, library, or both). 

Below is short explanation of remaining files in the project folder.

```
├── CMakeLists.txt
├── main
│   ├── CMakeLists.txt
│   └── main.c
└── README.md                  This is the file you are currently reading
```
Additionally, the sample project contains Makefile and component.mk files, used for the legacy Make based build system. 
They are not used or needed when building with CMake and idf.py.
