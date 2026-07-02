/**
 * @file main.c
 * @brief Sensor Monitor Application for SES-imagotag E300
 * 
 * Monitors battery, temperature, and other sensors.
 * Provides BLE notifications and display updates.
 */

#include "ses_sdk.h"
#include "utilities/error.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

/* Sensor types */
typedef enum {
    SENSOR_BATTERY = 0,
    SENSOR_TEMPERATURE,
    SENSOR_VOLTAGE,
    SENSOR_CURRENT,
    SENSOR_RSSI,
    SENSOR_ALL
} sensor_type_t;

/* Measurement structure */
typedef struct {
    uint32_t timestamp;
    sensor_type_t type;
    int32_t value;
    uint8_t units;
    uint16_t accuracy;
} measurement_t;

/* Sensor configuration */
typedef struct {
    bool enable_battery;
    bool enable_temperature;
    bool enable_voltage;
    bool enable_current;
    uint32_t update_interval_ms;
    uint32_t log_interval_ms;
    uint8_t ble_notify_threshold;
    uint8_t display_refresh_divider;
    uint16_t alarm_threshold_low;
    uint16_t alarm_threshold_high;
} sensor_config_t;

/* Sensor state */
typedef struct {
    sensor_config_t config;
    measurement_t measurements[32];
    uint16_t measurement_count;
    uint16_t measurement_index;
    uint32_t last_update_time;
    uint32_t last_log_time;
    uint32_t last_display_time;
    uint16_t display_refresh_counter;
    bool alarms_active[6];
    int32_t min_values[6];
    int32_t max_values[6];
    int32_t avg_values[6];
    uint32_t sample_count[6];
} sensor_state_t;

/* BLE sensor service UUIDs */
static const uint8_t SENSOR_SERVICE_UUID[] = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0};
static const uint8_t BATTERY_CHAR_UUID[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
static const uint8_t TEMP_CHAR_UUID[] = {0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10};
static const uint8_t VOLTAGE_CHAR_UUID[] = {0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18};
static const uint8_t CURRENT_CHAR_UUID[] = {0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20};

/* Global state */
static sensor_state_t state = {
    .config = {
        .enable_battery = true,
        .enable_temperature = true,
        .enable_voltage = true,
        .enable_current = false, /* Typically requires external sensing */
        .update_interval_ms = 1000,
        .log_interval_ms = 10000,
        .ble_notify_threshold = 10, /* Notify on 10% change */
        .display_refresh_divider = 10, /* Update display every 10 measurements */
        .alarm_threshold_low = 2800,   /* 2.8V */
        .alarm_threshold_high = 4200,  /* 4.2V */
    },
    .measurements = {{0}},
    .measurement_count = 0,
    .measurement_index = 0,
    .last_update_time = 0,
    .last_log_time = 0,
    .last_display_time = 0,
    .display_refresh_counter = 0,
    .alarms_active = {false, false, false, false, false, false},
    .min_values = {INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX, INT32_MAX},
    .max_values = {INT32_MIN, INT32_MIN, INT32_MIN, INT32_MIN, INT32_MIN, INT32_MIN},
    .avg_values = {0, 0, 0, 0, 0, 0},
    .sample_count = {0, 0, 0, 0, 0, 0}
};

/* BLE handles */
static ble_conn_handle_t conn_handle = BLE_CONN_HANDLE_INVALID;
static ble_char_handle_t battery_char_handle;
static ble_char_handle_t temp_char_handle;
static ble_char_handle_t voltage_char_handle;
static ble_char_handle_t current_char_handle;

/* Function prototypes */
static void system_init(void);
static void display_init(void);
static void ble_init_service(void);
static void read_sensors(void);
static void update_display(void);
static void log_measurements(void);
static void handle_ble_events(void);
static void check_alarms(void);
static void update_statistics(sensor_type_t type, int32_t value);
static void format_measurement_string(const measurement_t *meas, char *buffer, size_t size);

/**
 * @brief Main application entry point
 */
int main(void)
{
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Sensor Monitor starting");
    
    /* Initialize system */
    system_init();
    
    /* Initialize display */
    display_init();
    
    /* Initialize BLE service */
    ble_init_service();
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Sensor Monitor initialized");
    
    /* Main application loop */
    while (1) {
        uint32_t current_time = sdk_get_system_time();
        
        /* Read sensors at configured interval */
        if (current_time - state.last_update_time >= state.config.update_interval_ms) {
            state.last_update_time = current_time;
            read_sensors();
            check_alarms();
        }
        
        /* Update display periodically */
        update_display();
        
        /* Log measurements at configured interval */
        if (current_time - state.last_log_time >= state.config.log_interval_ms) {
            state.last_log_time = current_time;
            log_measurements();
        }
        
        /* Handle BLE events */
        handle_ble_events();
        
        /* Small delay to reduce CPU usage */
        sdk_delay_ms(10);
    }
    
    return 0;
}

/**
 * @brief Initialize system components
 */
static void system_init(void)
{
    sdk_system_config_t sdk_config = {
        .system_clock_hz = 64000000,
        .peripheral_clock_hz = 32000000,
        .display_config = {
            .width = DISPLAY_WIDTH,
            .height = DISPLAY_HEIGHT,
            .rotation = DISPLAY_ROTATION_0,
            .refresh_mode = DISPLAY_REFRESH_PARTIAL,
            .spi_speed_hz = 2000000,
            .spi_mode = 0,
            .use_hardware_reset = true,
            .use_busy_pin = true,
            .default_timeout_ms = 5000,
        },
        .ble_config = {
            .role = BLE_ROLE_PERIPHERAL,
            .addr = {{0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}, BLE_ADDR_TYPE_PUBLIC},
            .device_name = "SES-E300-Sensor",
            .mtu = 247,
            .preferred_phy = BLE_PHY_1M,
            .tx_power = 0,
            .event_queue_size = 32,
        },
        .heap_size = 16384,
        .stack_size = 8192,
        .enable_debug = true,
        .enable_logging = true,
    };
    
    /* Initialize SDK */
    sdk_error_t result = sdk_init(&sdk_config, 
                                  SDK_INIT_FLAG_HAL | SDK_INIT_FLAG_DISPLAY | SDK_INIT_FLAG_BLE);
    if (result != SDK_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "SDK initialization failed: %d", result);
    }
    
    /* Initialize error handling */
    if (!error_init()) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "Error system initialization failed");
    }
    
    /* Initialize sensor subsystems */
    if (state.config.enable_battery) {
        if (battery_init(NULL) != BATTERY_OK) {
            ERROR_WARNING(ERROR_DOMAIN_SYSTEM, 0, "Battery monitor init failed");
            state.config.enable_battery = false;
        }
    }
}

/**
 * @brief Initialize display for sensor monitoring
 */
static void display_init(void)
{
    display_error_t result = display_init(NULL);
    if (result != DISPLAY_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_DISPLAY, result,
                      "Display initialization failed: %d", result);
    }
    
    /* Clear and show header */
    display_clear(DISPLAY_COLOR_WHITE);
    display_draw_string(10, 10, "Sensor Monitor", &font_8x12, DISPLAY_COLOR_BLACK);
    display_draw_string(10, 30, "Initializing...", &font_6x8, DISPLAY_COLOR_BLACK);
    
    display_update(DISPLAY_REFRESH_FULL);
    
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0, "Display initialized");
}

/**
 * @brief Initialize BLE sensor service
 */
static void ble_init_service(void)
{
    /* Create sensor service */
    ble_error_t result = ble_service_create(SENSOR_SERVICE_UUID, 
                                            BLE_SERVICE_TYPE_PRIMARY, 4);
    if (result != BLE_OK) {
        ERROR_WARNING(ERROR_DOMAIN_BLE, result, "Sensor service creation failed");
        return;
    }
    
    /* Create battery characteristic */
    ble_char_config_t battery_char_config = {
        .uuid = BATTERY_CHAR_UUID,
        .properties = BLE_CHAR_PROP_READ | BLE_CHAR_PROP_NOTIFY,
        .permissions = BLE_SECURITY_MODE_1_LEVEL_1,
        .max_len = 4,
        .init_len = 0,
        .p_init_value = NULL,
        .is_variable_len = false,
        .cccd_write_access = BLE_SECURITY_MODE_1_LEVEL_1,
    };
    
    result = ble_char_create(&battery_char_config, &battery_char_handle);
    if (result != BLE_OK) {
        ERROR_WARNING(ERROR_DOMAIN_BLE, result, "Battery characteristic creation failed");
    }
    
    /* Create temperature characteristic */
    ble_char_config_t temp_char_config = {
        .uuid = TEMP_CHAR_UUID,
        .properties = BLE_CHAR_PROP_READ | BLE_CHAR_PROP_NOTIFY,
        .permissions = BLE_SECURITY_MODE_1_LEVEL_1,
        .max_len = 4,
        .init_len = 0,
        .p_init_value = NULL,
        .is_variable_len = false,
        .cccd_write_access = BLE_SECURITY_MODE_1_LEVEL_1,
    };
    
    result = ble_char_create(&temp_char_config, &temp_char_handle);
    if (result != BLE_OK) {
        ERROR_WARNING(ERROR_DOMAIN_BLE, result, "Temp characteristic creation failed");
    }
    
    /* Start advertising */
    uint8_t adv_data[] = {
        0x02, 0x01, 0x06,                         /* Flags */
        0x03, 0x03, 0x12, 0x18,                   /* Complete List of 16-bit Service UUIDs */
        0x11, 0x09,                               /* Complete Local Name */
        'S', 'E', 'S', '-', 'S', 'e', 'n', 's', 'o', 'r', '-', 'M', 'o', 'n', 'i', 't', 'o', 'r'
    };
    
    result = ble_start_advertising(adv_data, sizeof(adv_data), NULL, 0, NULL);
    if (result != BLE_OK) {
        ERROR_WARNING(ERROR_DOMAIN_BLE, result, "Advertising start failed");
    }
    
    ERROR_INFO(ERROR_DOMAIN_BLE, 0, "BLE sensor service initialized");
}

/**
 * @brief Read all enabled sensors
 */
static void read_sensors(void)
{
    uint32_t timestamp = sdk_get_system_time();
    
    /* Read battery level if enabled */
    if (state.config.enable_battery) {
        measurement_t meas = {0};
        meas.timestamp = timestamp;
        meas.type = SENSOR_BATTERY;
        meas.units = UNITS_PERCENT;
        meas.accuracy = 50; /* ±5% */
        
        int32_t voltage = battery_get_voltage();
        int32_t percent = battery_get_level();
        
        if (percent >= 0) {
            meas.value = percent;
            
            /* Store measurement */
            state.measurements[state.measurement_index] = meas;
            state.measurement_index = (state.measurement_index + 1) % 32;
            if (state.measurement_count < 32) state.measurement_count++;
            
            /* Update statistics */
            update_statistics(SENSOR_BATTERY, percent);
            
            /* Notify BLE clients if connected */
            if (conn_handle != BLE_CONN_HANDLE_INVALID) {
                uint8_t battery_data[4];
                battery_data[0] = (percent >> 24) & 0xFF;
                battery_data[1] = (percent >> 16) & 0xFF;
                battery_data[2] = (percent >> 8) & 0xFF;
                battery_data[3] = percent & 0xFF;
                
                ble_char_notify(battery_char_handle, battery_data, sizeof(battery_data));
            }
        }
    }
    
    /* Read temperature if enabled */
    if (state.config.enable_temperature) {
        measurement_t meas = {0};
        meas.timestamp = timestamp;
        meas.type = SENSOR_TEMPERATURE;
        meas.units = UNITS_CELSIUS;
        meas.accuracy = 20; /* ±2°C */
        
        int32_t temp = sdk_get_temperature();
        
        if (temp != INT32_MIN) { /* Check for valid reading */
            meas.value = temp;
            
            /* Store measurement */
            state.measurements[state.measurement_index] = meas;
            state.measurement_index = (state.measurement_index + 1) % 32;
            if (state.measurement_count < 32) state.measurement_count++;
            
            /* Update statistics */
            update_statistics(SENSOR_TEMPERATURE, temp);
            
            /* Notify BLE clients if connected */
            if (conn_handle != BLE_CONN_HANDLE_INVALID) {
                uint8_t temp_data[4];
                temp_data[0] = (temp >> 24) & 0xFF;
                temp_data[1] = (temp >> 16) & 0xFF;
                temp_data[2] = (temp >> 8) & 0xFF;
                temp_data[3] = temp & 0xFF;
                
                ble_char_notify(temp_char_handle, temp_data, sizeof(temp_data));
            }
        }
    }
    
    /* Read system voltage if enabled */
    if (state.config.enable_voltage) {
        measurement_t meas = {0};
        meas.timestamp = timestamp;
        meas.type = SENSOR_VOLTAGE;
        meas.units = UNITS_MILLIVOLTS;
        meas.accuracy = 100; /* ±100mV */
        
        int32_t voltage = sdk_get_system_voltage();
        
        if (voltage > 0) {
            meas.value = voltage;
            
            /* Store measurement */
            state.measurements[state.measurement_index] = meas;
            state.measurement_index = (state.measurement_index + 1) % 32;
            if (state.measurement_count < 32) state.measurement_count++;
            
            /* Update statistics */
            update_statistics(SENSOR_VOLTAGE, voltage);
            
            /* Notify BLE clients if connected */
            if (conn_handle != BLE_CONN_HANDLE_INVALID) {
                uint8_t voltage_data[4];
                voltage_data[0] = (voltage >> 24) & 0xFF;
                voltage_data[1] = (voltage >> 16) & 0xFF;
                voltage_data[2] = (voltage >> 8) & 0xFF;
                voltage_data[3] = voltage & 0xFF;
                
                ble_char_notify(voltage_char_handle, voltage_data, sizeof(voltage_data));
            }
        }
    }
}

/**
 * @brief Update display with sensor readings
 */
static void update_display(void)
{
    static uint32_t last_display_update = 0;
    uint32_t current_time = sdk_get_system_time();
    
    /* Only update display at configured rate */
    state.display_refresh_counter++;
    if (state.display_refresh_counter < state.config.display_refresh_divider) {
        return;
    }
    state.display_refresh_counter = 0;
    
    /* Clear display area */
    display_rect_t clear_area = {0, 30, DISPLAY_WIDTH, DISPLAY_HEIGHT - 30};
    display_draw_rect(clear_area.x, clear_area.y,
                     clear_area.width, clear_area.height,
                     DISPLAY_COLOR_WHITE, true);
    
    /* Draw header */
    display_draw_string(10, 10, "Sensor Monitor", &font_8x12, DISPLAY_COLOR_BLACK);
    
    int y_pos = 35;
    char buffer[64];
    
    /* Display battery status */
    if (state.config.enable_battery) {
        if (state.sample_count[SENSOR_BATTERY] > 0) {
            int32_t current_battery = state.avg_values[SENSOR_BATTERY];
            snprintf(buffer, sizeof(buffer), "Battery: %d%%", current_battery);
            display_draw_string(10, y_pos, buffer, &font_6x8, DISPLAY_COLOR_BLACK);
            y_pos += 15;
            
            if (state.alarms_active[SENSOR_BATTERY]) {
                display_draw_string(DISPLAY_WIDTH - 50, y_pos - 15, "LOW!", &font_6x8, DISPLAY_COLOR_RED);
            }
        } else {
            display_draw_string(10, y_pos, "Battery: ---", &font_6x8, DISPLAY_COLOR_GRAY);
            y_pos += 15;
        }
    }
    
    /* Display temperature */
    if (state.config.enable_temperature) {
        if (state.sample_count[SENSOR_TEMPERATURE] > 0) {
            int32_t current_temp = state.avg_values[SENSOR_TEMPERATURE];
            snprintf(buffer, sizeof(buffer), "Temp: %d C", current_temp);
            display_draw_string(10, y_pos, buffer, &font_6x8, DISPLAY_COLOR_BLACK);
            y_pos += 15;
        } else {
            display_draw_string(10, y_pos, "Temp: ---", &font_6x8, DISPLAY_COLOR_GRAY);
            y_pos += 15;
        }
    }
    
    /* Display voltage */
    if (state.config.enable_voltage) {
        if (state.sample_count[SENSOR_VOLTAGE] > 0) {
            int32_t current_voltage = state.avg_values[SENSOR_VOLTAGE];
            snprintf(buffer, sizeof(buffer), "Voltage: %d mV", current_voltage);
            display_draw_string(10, y_pos, buffer, &font_6x8, DISPLAY_COLOR_BLACK);
            y_pos += 15;
        } else {
            display_draw_string(10, y_pos, "Voltage: ---", &font_6x8, DISPLAY_COLOR_GRAY);
            y_pos += 15;
        }
    }
    
    /* Display BLE connection status */
    snprintf(buffer, sizeof(buffer), "BLE: %s", 
             conn_handle != BLE_CONN_HANDLE_INVALID ? "Connected" : "Disconnected");
    display_draw_string(10, y_pos, buffer, &font_6x8, 
                       conn_handle != BLE_CONN_HANDLE_INVALID ? DISPLAY_COLOR_GREEN : DISPLAY_COLOR_GRAY);
    y_pos += 15;
    
    /* Display sample count */
    snprintf(buffer, sizeof(buffer), "Samples: %u", state.measurement_count);
    display_draw_string(10, y_pos, buffer, &font_6x8, DISPLAY_COLOR_GRAY);
    
    /* Update display */
    display_update_partial(&clear_area, DISPLAY_REFRESH_PARTIAL);
    
    last_display_update = current_time;
}

/**
 * @brief Log measurements to debug output
 */
static void log_measurements(void)
{
    if (state.measurement_count == 0) return;
    
    sdk_debug_printf("=== Sensor Measurements ===\n");
    sdk_debug_printf("Time: %lu ms\n", sdk_get_system_time());
    
    /* Log statistics for each sensor type */
    if (state.config.enable_battery && state.sample_count[SENSOR_BATTERY] > 0) {
        sdk_debug_printf("Battery: min=%d, max=%d, avg=%d (samples=%u)\n",
                        state.min_values[SENSOR_BATTERY],
                        state.max_values[SENSOR_BATTERY],
                        state.avg_values[SENSOR_BATTERY],
                        state.sample_count[SENSOR_BATTERY]);
    }
    
    if (state.config.enable_temperature && state.sample_count[SENSOR_TEMPERATURE] > 0) {
        sdk_debug_printf("Temperature: min=%d, max=%d, avg=%d (samples=%u)\n",
                        state.min_values[SENSOR_TEMPERATURE],
                        state.max_values[SENSOR_TEMPERATURE],
                        state.avg_values[SENSOR_TEMPERATURE],
                        state.sample_count[SENSOR_TEMPERATURE]);
    }
    
    if (state.config.enable_voltage && state.sample_count[SENSOR_VOLTAGE] > 0) {
        sdk_debug_printf("Voltage: min=%d, max=%d, avg=%d (samples=%u)\n",
                        state.min_values[SENSOR_VOLTAGE],
                        state.max_values[SENSOR_VOLTAGE],
                        state.avg_values[SENSOR_VOLTAGE],
                        state.sample_count[SENSOR_VOLTAGE]);
    }
    
    sdk_debug_printf("BLE: %s\n", 
                    conn_handle != BLE_CONN_HANDLE_INVALID ? "Connected" : "Disconnected");
    sdk_debug_printf("===========================\n");
}

/**
 * @brief Handle BLE events
 */
static void handle_ble_events(void)
{
    ble_event_t event;
    while (ble_event_get(&event) == BLE_OK) {
        switch (event.type) {
            case BLE_EVT_CONNECTED:
                conn_handle = event.data.connected.conn_handle;
                ERROR_INFO(ERROR_DOMAIN_BLE, 0, "BLE connected");
                break;
                
            case BLE_EVT_DISCONNECTED:
                conn_handle = BLE_CONN_HANDLE_INVALID;
                ERROR_INFO(ERROR_DOMAIN_BLE, 0, "BLE disconnected");
                
                /* Restart advertising */
                ble_start_advertising(NULL, 0, NULL, 0, NULL);
                break;
                
            case BLE_EVT_WRITE:
                /* Handle characteristic writes if needed */
                break;
                
            default:
                break;
        }
    }
}

/**
 * @brief Check for alarm conditions
 */
static void check_alarms(void)
{
    /* Check battery voltage alarm */
    if (state.config.enable_voltage && state.sample_count[SENSOR_VOLTAGE] > 0) {
        int32_t current_voltage = state.avg_values[SENSOR_VOLTAGE];
        
        if (current_voltage < state.config.alarm_threshold_low) {
            if (!state.alarms_active[SENSOR_VOLTAGE]) {
                state.alarms_active[SENSOR_VOLTAGE] = true;
                ERROR_WARNING(ERROR_DOMAIN_APPLICATION, 0,
                             "Low voltage alarm: %d mV", current_voltage);
            }
        } else if (current_voltage > state.config.alarm_threshold_high) {
            if (!state.alarms_active[SENSOR_VOLTAGE]) {
                state.alarms_active[SENSOR_VOLTAGE] = true;
                ERROR_WARNING(ERROR_DOMAIN_APPLICATION, 0,
                             "High voltage alarm: %d mV", current_voltage);
            }
        } else {
            state.alarms_active[SENSOR_VOLTAGE] = false;
        }
    }
}

/**
 * @brief Update statistics for a sensor type
 */
static void update_statistics(sensor_type_t type, int32_t value)
{
    if (type >= 6) return; /* Sanity check */
    
    /* Update min/max */
    if (value < state.min_values[type]) {
        state.min_values[type] = value;
    }
    if (value > state.max_values[type]) {
        state.max_values[type] = value;
    }
    
    /* Update running average */
    if (state.sample_count[type] == 0) {
        state.avg_values[type] = value;
    } else {
        /* Simple running average */
        state.avg_values[type] = (state.avg_values[type] * state.sample_count[type] + value) 
                                / (state.sample_count[type] + 1);
    }
    
    state.sample_count[type]++;
}

/**
 * @brief Format measurement as string
 */
static void format_measurement_string(const measurement_t *meas, char *buffer, size_t size)
{
    if (!meas || !buffer) return;
    
    const char *type_str;
    const char *unit_str;
    
    switch (meas->type) {
        case SENSOR_BATTERY:
            type_str = "Battery";
            unit_str = "%";
            break;
        case SENSOR_TEMPERATURE:
            type_str = "Temperature";
            unit_str = "°C";
            break;
        case SENSOR_VOLTAGE:
            type_str = "Voltage";
            unit_str = "mV";
            break;
        case SENSOR_CURRENT:
            type_str = "Current";
            unit_str = "mA";
            break;
        default:
            type_str = "Unknown";
            unit_str = "";
            break;
    }
    
    snprintf(buffer, size, "%s: %d %s ±%u", 
             type_str, meas->value, unit_str, meas->accuracy);
}

/**
 * @brief System tick handler
 */
void SysTick_Handler(void)
{
    /* Used for timing if needed */
}

/**
 * @brief Default interrupt handler
 */
void Default_Handler(void)
{
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_HARDWARE,
                 "Unhandled interrupt in sensor monitor");
}