# SDK Usage and Examples

## Overview

This document provides guidance on using the SES-imagotag E300 Software Development Kit (SDK). The SDK is designed to be modular, portable, and easy to use for both firmware development and reverse engineering.

## SDK Architecture

### Directory Structure
```
sdk/
├── include/           # Public headers
│   ├── hal/          # Hardware Abstraction Layer
│   ├── drivers/      # Device drivers
│   ├── middleware/   # Higher-level services
│   └── utilities/    # Utility functions
├── lib/              # Pre-built libraries (if any)
└── examples/         # Example applications
```

### Core Components

#### 1. Hardware Abstraction Layer (HAL)
- **Purpose:** Abstract hardware-specific details
- **Location:** `sdk/include/hal/`
- **Key Files:**
  - `hal_gpio.h` - GPIO abstraction
  - `hal_spi.h` - SPI interface
  - `hal_i2c.h` - I2C interface (if available)
  - `hal_timer.h` - Timer abstraction
  - `hal_rtc.h` - Real-time clock
  - `hal_power.h` - Power management

#### 2. Device Drivers
- **Purpose:** Control specific hardware components
- **Location:** `sdk/include/drivers/`
- **Key Files:**
  - `drv_display.h` - E-Ink display driver
  - `drv_ble.h` - BLE radio driver
  - `drv_flash.h` - Flash memory driver
  - `drv_battery.h` - Battery monitor
  - `drv_temperature.h` - Temperature sensor

#### 3. Middleware
- **Purpose:** Higher-level services and frameworks
- **Location:** `sdk/include/middleware/`
- **Key Files:**
  - `mw_ble_stack.h` - BLE stack abstraction
  - `mw_display_manager.h` - Display management
  - `mw_power_manager.h` - Power management
  - `mw_logging.h` - Structured logging
  - `mw_config.h` - Configuration management

## Getting Started

### Including the SDK

#### Basic Inclusion
```c
// Include the main SDK header
#include "ses_sdk.h"

// Or include specific components
#include "hal/hal_gpio.h"
#include "drivers/drv_display.h"
#include "middleware/mw_ble_stack.h"
```

#### SDK Initialization
```c
#include "ses_sdk.h"

int main(void) {
    // Initialize the SDK
    sdk_status_t status = sdk_init();
    if (status != SDK_OK) {
        // Handle initialization error
        return -1;
    }
    
    // SDK is now ready to use
    // ...
    
    return 0;
}
```

### Configuration

#### SDK Configuration Structure
```c
// SDK configuration
typedef struct {
    // HAL configuration
    hal_config_t hal_config;
    
    // Driver configuration
    display_config_t display_config;
    ble_config_t ble_config;
    
    // Middleware configuration
    logging_config_t logging_config;
    power_config_t power_config;
    
    // Application-specific configuration
    void *app_config;
} sdk_config_t;

// Example configuration
sdk_config_t my_config = {
    .hal_config = {
        .clock_speed = CLOCK_64MHZ,
        .gpio_debounce_ms = 10,
    },
    .display_config = {
        .width = 248,
        .height = 128,
        .refresh_mode = REFRESH_PARTIAL,
    },
    .ble_config = {
        .device_name = "SES-E300",
        .adv_interval_ms = 100,
        .tx_power = TX_POWER_0DBM,
    },
    .logging_config = {
        .level = LOG_LEVEL_INFO,
        .output = LOG_OUTPUT_UART,
    },
};
```

## HAL Usage Examples

### GPIO Operations
```c
#include "hal/hal_gpio.h"

// Configure GPIO pin
gpio_config_t led_config = {
    .pin = GPIO_PIN_13,
    .mode = GPIO_MODE_OUTPUT_PP,
    .pull = GPIO_PULL_NONE,
    .speed = GPIO_SPEED_HIGH,
};

hal_gpio_init(&led_config);

// Toggle LED
hal_gpio_toggle(GPIO_PIN_13);

// Read button state
gpio_config_t button_config = {
    .pin = GPIO_PIN_0,
    .mode = GPIO_MODE_INPUT,
    .pull = GPIO_PULL_UP,
};

hal_gpio_init(&button_config);
bool button_pressed = hal_gpio_read(GPIO_PIN_0) == GPIO_PIN_RESET;
```

### SPI Communication
```c
#include "hal/hal_spi.h"

// SPI configuration
spi_config_t spi_config = {
    .instance = SPI_INSTANCE_1,
    .mode = SPI_MODE_0,
    .data_size = SPI_DATA_SIZE_8BIT,
    .baud_prescaler = SPI_BAUD_PRESCALER_32,
    .direction = SPI_DIRECTION_2LINES,
};

hal_spi_init(&spi_config);

// Transfer data
uint8_t tx_data[4] = {0x01, 0x02, 0x03, 0x04};
uint8_t rx_data[4];

hal_spi_transmit_receive(tx_data, rx_data, 4, 1000); // 1 second timeout
```

### Timer Operations
```c
#include "hal/hal_timer.h"

// Timer configuration
timer_config_t timer_config = {
    .instance = TIMER_INSTANCE_2,
    .prescaler = 63999,  // 64MHz / 64000 = 1kHz
    .period = 999,       // 1 second interval
    .auto_reload = true,
};

hal_timer_init(&timer_config);

// Start timer
hal_timer_start(TIMER_INSTANCE_2);

// Check if timer has expired
if (hal_timer_get_flag(TIMER_INSTANCE_2, TIMER_FLAG_UPDATE)) {
    hal_timer_clear_flag(TIMER_INSTANCE_2, TIMER_FLAG_UPDATE);
    
    // Timer interrupt occurred
    // Handle periodic task
}
```

## Driver Usage Examples

### Display Driver
```c
#include "drivers/drv_display.h"

// Initialize display
display_init();

// Clear display to white
display_clear(DISPLAY_COLOR_WHITE);

// Draw a rectangle
display_draw_rect(10, 10, 100, 50, DISPLAY_COLOR_BLACK, false);

// Draw text
display_draw_string(20, 20, "Hello World!", &font_8x16, DISPLAY_COLOR_BLACK);

// Update display (full refresh)
display_update();

// Partial update (only changed region)
display_update_partial(10, 10, 100, 50);
```

### BLE Driver
```c
#include "drivers/drv_ble.h"

// Initialize BLE
ble_init();

// Start advertising
ble_start_advertising();

// Check connection status
if (ble_is_connected()) {
    // Send data
    uint8_t data[] = {0x01, 0x02, 0x03};
    ble_send_data(data, sizeof(data));
    
    // Receive data
    uint8_t buffer[256];
    size_t received = ble_receive_data(buffer, sizeof(buffer));
    
    if (received > 0) {
        // Process received data
    }
}
```

### Battery Monitor
```c
#include "drivers/drv_battery.h"

// Initialize battery monitor
battery_init();

// Get battery voltage
uint16_t voltage_mv = battery_get_voltage();

// Get battery percentage
uint8_t percentage = battery_get_percentage();

// Check if battery is low
if (battery_is_low()) {
    // Enter low-power mode or warn user
}

// Get charging status (if supported)
charging_status_t status = battery_get_charging_status();
```

## Middleware Usage Examples

### BLE Stack
```c
#include "middleware/mw_ble_stack.h"

// Define a custom service
ble_service_t my_service = {
    .uuid = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0,
             0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF1},
    .primary = true,
    .characteristics = my_characteristics,
    .num_characteristics = 2,
};

// Add service to BLE stack
ble_stack_add_service(&my_service);

// Start BLE stack
ble_stack_start();

// Handle BLE events
void ble_event_handler(ble_event_t event, void *data) {
    switch (event) {
        case BLE_EVENT_CONNECTED:
            printf("Device connected\n");
            break;
            
        case BLE_EVENT_DISCONNECTED:
            printf("Device disconnected\n");
            break;
            
        case BLE_EVENT_DATA_RECEIVED:
            printf("Data received: %zu bytes\n", 
                   ((ble_data_event_t*)data)->length);
            break;
    }
}

// Register event handler
ble_stack_register_event_handler(ble_event_handler);
```

### Display Manager
```c
#include "middleware/mw_display_manager.h"

// Initialize display manager
display_manager_init();

// Create a display context
display_context_t *ctx = display_manager_create_context();

// Set display content
display_context_set_text(ctx, "Hello World!", 20, 20);
display_context_set_rect(ctx, 10, 10, 100, 50, true);
display_context_set_image(ctx, &my_image, 50, 50);

// Update display with context
display_manager_update(ctx);

// Schedule periodic updates
display_manager_schedule_update(ctx, 1000); // Update every second

// Clean up
display_manager_destroy_context(ctx);
```

### Power Manager
```c
#include "middleware/mw_power_manager.h"

// Initialize power manager
power_manager_init();

// Register power state change handler
void power_state_handler(power_state_t new_state) {
    printf("Power state changed to: %d\n", new_state);
}

power_manager_register_state_handler(power_state_handler);

// Enter low-power mode based on conditions
if (should_enter_sleep()) {
    power_manager_enter_state(POWER_STATE_SLEEP);
}

// Monitor power consumption
power_stats_t stats = power_manager_get_stats();
printf("Average current: %u uA\n", stats.avg_current_ua);
printf("Battery life: %u hours\n", stats.estimated_battery_hours);

// Configure wakeup sources
wakeup_source_t wakeup_sources[] = {
    {.type = WAKEUP_BUTTON, .pin = GPIO_PIN_0},
    {.type = WAKEUP_RTC, .timeout_ms = 3600000}, // 1 hour
};

power_manager_configure_wakeup(wakeup_sources, 2);
```

### Logging System
```c
#include "middleware/mw_logging.h"

// Initialize logging
logging_init();

// Log messages at different levels
LOG_ERROR("This is an error message");
LOG_WARNING("This is a warning message");
LOG_INFO("This is an info message");
LOG_DEBUG("This is a debug message");

// Log with formatting
LOG_INFO("Device temperature: %d°C", temperature);
LOG_DEBUG("Received %zu bytes from BLE", data_length);

// Set log level (filter messages)
logging_set_level(LOG_LEVEL_INFO); // Only show INFO, WARNING, ERROR

// Change log output
logging_set_output(LOG_OUTPUT_BLE); // Send logs over BLE

// Structured logging
LOG_STRUCTURED(LOG_STRUCT_BLE_EVENT, 
               "connected", "true",
               "rssi", "%d", rssi,
               "mtu", "%d", mtu);
```

## Example Applications

### Basic Example: Blinky
```c
/**
 * @file blinky.c
 * @brief Basic LED blinking example
 */

#include "hal/hal_gpio.h"
#include "hal/hal_timer.h"

// LED configuration
#define LED_PIN GPIO_PIN_13

int main(void) {
    // Initialize GPIO for LED
    gpio_config_t led_config = {
        .pin = LED_PIN,
        .mode = GPIO_MODE_OUTPUT_PP,
        .pull = GPIO_PULL_NONE,
        .speed = GPIO_SPEED_LOW,
    };
    hal_gpio_init(&led_config);
    
    // Initialize timer for delays
    timer_config_t timer_config = {
        .instance = TIMER_INSTANCE_2,
        .prescaler = 63999,  // 1ms tick
        .period = 999,       // 1 second
    };
    hal_timer_init(&timer_config);
    hal_timer_start(TIMER_INSTANCE_2);
    
    while (1) {
        // Toggle LED
        hal_gpio_toggle(LED_PIN);
        
        // Wait for timer
        while (!hal_timer_get_flag(TIMER_INSTANCE_2, TIMER_FLAG_UPDATE));
        hal_timer_clear_flag(TIMER_INSTANCE_2, TIMER_FLAG_UPDATE);
    }
    
    return 0;
}
```

### Display Example: Image Viewer
```c
/**
 * @file image_viewer.c
 * @brief Display image viewer example
 */

#include "drivers/drv_display.h"
#include "middleware/mw_display_manager.h"

// Image data (1-bit monochrome, 248x128)
const uint8_t test_image[4096] = {
    // Image data would go here
    // This is just a placeholder
};

int main(void) {
    // Initialize display
    display_init();
    
    // Clear display
    display_clear(DISPLAY_COLOR_WHITE);
    
    // Draw image
    display_draw_image(test_image, 0, 0, 248, 128);
    
    // Update display
    display_update();
    
    // Wait for button press or timeout
    while (!button_pressed()) {
        // Could add slideshow functionality here
        delay_ms(1000);
    }
    
    return 0;
}
```

### BLE Example: Data Logger
```c
/**
 * @file data_logger.c
 * @brief BLE data logging example
 */

#include "drivers/drv_ble.h"
#include "drivers/drv_battery.h"
#include "middleware/mw_logging.h"

// Custom BLE service for data logging
ble_service_t data_logger_service = {
    .uuid = { /* Custom UUID */ },
    .characteristics = {
        {
            .uuid = { /* Data characteristic UUID */ },
            .properties = BLE_CHAR_PROP_READ | BLE_CHAR_PROP_NOTIFY,
            .value = log_data,
            .value_len = sizeof(log_data),
        },
        {
            .uuid = { /* Control characteristic UUID */ },
            .properties = BLE_CHAR_PROP_READ | BLE_CHAR_PROP_WRITE,
            .value = &control_data,
            .value_len = sizeof(control_data),
        },
    },
    .num_characteristics = 2,
};

// Log data structure
typedef struct {
    uint32_t timestamp;
    uint16_t battery_mv;
    int8_t temperature_c;
    uint8_t signal_strength;
} log_entry_t;

log_entry_t current_log;
uint8_t log_data[sizeof(log_entry_t)];

int main(void) {
    // Initialize subsystems
    ble_init();
    battery_init();
    logging_init();
    
    // Add custom service
    ble_add_service(&data_logger_service);
    
    // Start advertising
    ble_start_advertising();
    
    LOG_INFO("Data logger started");
    
    while (1) {
        // Update log data
        current_log.timestamp = get_timestamp();
        current_log.battery_mv = battery_get_voltage();
        current_log.temperature_c = get_temperature();
        current_log.signal_strength = ble_get_rssi();
        
        // Copy to characteristic value
        memcpy(log_data, &current_log, sizeof(current_log));
        
        // Notify connected devices
        if (ble_is_connected()) {
            ble_notify_characteristic(/* characteristic handle */, 
                                      log_data, sizeof(log_data));
        }
        
        // Log to local storage
        LOG_DEBUG("Logged: battery=%dmV, temp=%d°C", 
                 current_log.battery_mv, current_log.temperature_c);
        
        // Wait before next sample
        delay_ms(60000); // Sample every minute
    }
    
    return 0;
}
```

## Building with the SDK

### CMake Integration
```cmake
# CMakeLists.txt example
cmake_minimum_required(VERSION 3.10)
project(ses_example)

# Include SDK
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../sdk)

# Create executable
add_executable(example_app
    main.c
    app_logic.c
)

# Link with SDK
target_link_libraries(example_app
    ses_sdk
)

# Include SDK headers
target_include_directories(example_app PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../sdk/include
)
```

### Makefile Integration
```makefile
# Makefile example
CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m0 -mthumb -Os -I../sdk/include
LDFLAGS = -Tlinker.ld -nostdlib

SDK_DIR = ../sdk
SDK_SOURCES = $(wildcard $(SDK_DIR)/src/*.c)
SDK_OBJECTS = $(SDK_SOURCES:.c=.o)

example_app.elf: main.o $(SDK_OBJECTS)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o *.elf
```

## Testing and Debugging

### Unit Testing
```c
// test_display.c - Example unit test
#include "unity.h"
#include "drivers/drv_display.h"

void setUp(void) {
    // Initialize test environment
}

void tearDown(void) {
    // Clean up test environment
}

void test_display_init(void) {
    // Test display initialization
    TEST_ASSERT_EQUAL(DISPLAY_OK, display_init());
}

void test_display_clear(void) {
    display_init();
    
    // Test clearing to white
    TEST_ASSERT_EQUAL(DISPLAY_OK, display_clear(DISPLAY_COLOR_WHITE));
    
    // Test clearing to black
    TEST_ASSERT_EQUAL(DISPLAY_OK, display_clear(DISPLAY_COLOR_BLACK));
}

int main(void) {
    UNITY_BEGIN();
    
    RUN_TEST(test_display_init);
    RUN_TEST(test_display_clear);
    
    return UNITY_END();
}
```

### Integration Testing
```python
# test_integration.py - Python integration test
import pytest
from tools.ble_scanner import BLEScanner
from tools.image_converter import ImageConverter

def test_ble_communication():
    """Test BLE communication with device."""
    scanner = BLEScanner()
    devices = scanner.scan(timeout=5)
    
    # Find our device
    device = None
    for d in devices:
        if d.name == "SES-E300":
            device = d
            break
    
    assert device is not None, "Device not found"
    
    # Connect and test basic functionality
    with device.connect() as conn:
        # Test service discovery
        services = conn.discover_services()
        assert len(services) > 0
        
        # Test characteristic reading
        for service in services:
            chars = conn.discover_characteristics(service)
            assert len(chars) > 0

def test_display_functionality():
    """Test display functionality."""
    converter = ImageConverter()
    
    # Convert test image
    test_image = create_test_image(248, 128)
    image_data = converter.convert(test_image, format='raw')
    
    # Verify image data
    assert len(image_data) == 4096  # 248x128/8 = 3968, padded to 4KB
    assert all(0 <= b <= 255 for b in image_data)
```

## Best Practices

### 1. Error Handling
```c
// Always check return values
sdk_status_t status = sdk_function();
if (status != SDK_OK) {
    LOG_ERROR("Function failed: %d", status);
    // Handle error appropriately
    return ERROR_HANDLED;
}

// Use SDK error codes
switch (status) {
    case SDK_OK:
        // Success
        break;
    case SDK_ERROR_INVALID_PARAM:
        // Invalid parameter
        break;
    case SDK_ERROR_HARDWARE:
        // Hardware error
        break;
    default:
        // Unknown error
        break;
}
```

### 2. Resource Management
```c
// Always initialize before use
display_context_t *ctx = display_manager_create_context();
if (!ctx) {
    // Handle allocation failure
    return;
}

// Use resource
display_context_set_text(ctx, "Hello", 0, 0);

// Always clean up
display_manager_destroy_context(ctx);
ctx = NULL;  // Prevent use-after-free
```

### 3. Power Optimization
```c
// Only enable what you need
power_manager_enter_state(POWER_STATE_SLEEP);

// Wake up for operations
power_manager_wake();

// Perform operation
display_update();

// Return to sleep
power_manager_enter_state(POWER_STATE_SLEEP);

// Use efficient update methods
if (display_needs_update) {
    // Use partial update if possible
    if (can_use_partial_update()) {
        display_update_partial(dirty_x, dirty_y, dirty_w, dirty_h);
    } else {
        display_update();  // Full update
    }
}
```

### 4. Thread Safety
```c
// Use mutexes for shared resources
static mutex_t display_mutex;

void safe_display_update(void) {
    mutex_lock(&display_mutex);
    
    // Critical section
    display_update();
    
    mutex_unlock(&display_mutex);
}

// Avoid blocking in interrupt handlers
void interrupt_handler(void) {
    // Set flag instead of direct action
    display_update_needed = true;
    
    // Actual update in main loop
    if (display_update_needed) {
        safe_display_update();
        display_update_needed = false;
    }
}
```

## Troubleshooting

### Common Issues

#### 1. SDK Initialization Fails
**Symptoms:** `sdk_init()` returns error
**Possible Causes:**
- Hardware not properly connected
- Incorrect configuration
- Missing dependencies
**Solutions:**
- Check hardware connections
- Verify configuration values
- Ensure all required components are included

#### 2. Display Not Updating
**Symptoms:** Screen remains blank or unchanged
**Possible Causes:**
- Incorrect display initialization
- Wrong timing parameters
- Power supply issues
**Solutions:**
- Verify display initialization sequence
- Check timing parameters in configuration
- Measure display power supply voltages

#### 3. BLE Connection Issues
**Symptoms:** Cannot connect or maintain connection
**Possible Causes:**
- Incorrect BLE configuration
- Radio interference
- Power level too low
**Solutions:**
- Verify BLE configuration parameters
- Check for nearby interference sources
- Increase transmit power if needed

### Debugging Tips

#### Enable Debug Logging
```c
// Set maximum debug level
logging_set_level(LOG_LEVEL_DEBUG);

// Add debug statements
LOG_DEBUG("Entering function: %s", __func__);
LOG_DEBUG("Parameter value: %d", parameter);

// Check return values
sdk_status_t status = function_call();
LOG_DEBUG("Function returned: %d", status);
```

#### Use Hardware Debugging
```c
// Add debug pins
void set_debug_pin(bool state) {
    hal_gpio_write(DEBUG_PIN, state ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

// Time critical sections
set_debug_pin(true);
critical_operation();
set_debug_pin(false);

// Measure execution time with oscilloscope
```

## Contributing to the SDK

### Adding New Features
1. **Follow Coding Standards**
   - Use consistent naming conventions
   - Add comprehensive documentation
   - Include unit tests

2. **Create Pull Request**
   - Fork the repository
   - Create feature branch
   - Submit PR with description

3. **Update Documentation**
   - Update this document if needed
   - Add example code
   - Document API changes

### Reporting Issues
1. **Check Existing Issues**
   - Search for similar issues
   - Check if already fixed

2. **Create Detailed Report**
   - Describe the problem
   - Include reproduction steps
   - Add relevant logs

3. **Provide Context**
   - Hardware version
   - SDK version
   - Test environment

## Version Compatibility

### SDK Versioning
```
Major.Minor.Patch
│     │     └── Patch: Bug fixes, no API changes
│     └── Minor: New features, backward compatible
└── Major: Breaking API changes
```

### Backward Compatibility
- **Minor versions:** Fully backward compatible
- **Major versions:** May require code changes
- **Deprecation:** Features deprecated before removal

### Migration Guide
When upgrading between major versions:
1. Check release notes for breaking changes
2. Update deprecated API calls
3. Test thoroughly before deployment

## Resources

### Documentation
- [API Reference](api/) - Complete API documentation
- [Examples](examples/) - Example applications
- [Hardware Guide](../docs/hardware.md) - Hardware specifications

### Community
- [GitHub Issues](https://github.com/Night-Traders-Dev/SES-imagotag/issues) - Bug reports and feature requests
- [Discussions](https://github.com/Night-Traders-Dev/SES-imagotag/discussions) - Community discussions
- [Wiki](../wiki/) - Additional resources and tutorials

### Support
- Check documentation first
- Search existing issues
- Ask in community discussions
- Create new issue if needed

---

*This document will be updated as the SDK evolves and new features are added. Always check the latest version for the most current information.*