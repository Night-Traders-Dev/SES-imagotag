/**
 * @file ses_sdk.h
 * @brief SES-imagotag E300 Software Development Kit - Main Header
 * 
 * This is the main header file for the SES-imagotag E300 SDK.
 * It includes all SDK components and provides system-wide functionality.
 */

#ifndef SES_SDK_H
#define SES_SDK_H

#include "hal.h"
#include "drivers/drv_display.h"
#include "drivers/drv_ble.h"
#include "drivers/drv_flash.h"
#include "drivers/drv_battery.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup ses_sdk SES-imagotag SDK
 * @{
 */

/**
 * @brief SDK version information
 */
typedef struct {
    uint8_t major;          /**< Major version number */
    uint8_t minor;          /**< Minor version number */
    uint8_t patch;          /**< Patch version number */
    uint32_t build;         /**< Build number */
    const char *date;       /**< Build date string */
    const char *time;       /**< Build time string */
    const char *git_hash;   /**< Git commit hash */
} sdk_version_t;

/**
 * @brief SDK system configuration
 */
typedef struct {
    uint32_t system_clock_hz;          /**< System clock frequency in Hz */
    uint32_t peripheral_clock_hz;      /**< Peripheral clock frequency in Hz */
    display_config_t display_config;   /**< Display configuration */
    ble_config_t ble_config;           /**< BLE configuration */
    flash_config_t flash_config;       /**< Flash configuration */
    battery_config_t battery_config;   /**< Battery configuration */
    uint32_t heap_size;                /**< Heap size in bytes */
    uint32_t stack_size;               /**< Stack size in bytes */
    bool enable_debug;                 /**< Enable debug features */
    bool enable_logging;               /**< Enable system logging */
} sdk_system_config_t;

/**
 * @brief SDK initialization flags
 */
typedef enum {
    SDK_INIT_FLAG_NONE = 0,
    SDK_INIT_FLAG_HAL = (1 << 0),
    SDK_INIT_FLAG_DISPLAY = (1 << 1),
    SDK_INIT_FLAG_BLE = (1 << 2),
    SDK_INIT_FLAG_FLASH = (1 << 3),
    SDK_INIT_FLAG_BATTERY = (1 << 4),
    SDK_INIT_FLAG_ALL = 0xFFFF
} sdk_init_flag_t;

/**
 * @brief SDK error codes
 */
typedef enum {
    SDK_OK = 0,                     /**< Operation successful */
    SDK_ERROR_INIT_FAILED = -1,     /**< Initialization failed */
    SDK_ERROR_NOT_INITIALIZED = -2, /**< SDK not initialized */
    SDK_ERROR_INVALID_CONFIG = -3,  /**< Invalid configuration */
    SDK_ERROR_HARDWARE = -4,        /**< Hardware error */
    SDK_ERROR_TIMEOUT = -5,         /**< Operation timeout */
    SDK_ERROR_BUSY = -6,            /**< Resource busy */
    SDK_ERROR_NO_MEMORY = -7,       /**< Memory allocation failed */
    SDK_ERROR_INVALID_PARAM = -8,   /**< Invalid parameter */
    SDK_ERROR_UNSUPPORTED = -9,     /**< Unsupported operation */
    SDK_ERROR_COMMUNICATION = -10,  /**< Communication error */
    SDK_ERROR_SECURITY = -11        /**< Security error */
} sdk_error_t;

/**
 * @brief System status information
 */
typedef struct {
    uint32_t uptime_ms;             /**< System uptime in milliseconds */
    uint8_t battery_percent;        /**< Battery percentage (0-100) */
    int8_t temperature_c;           /**< Temperature in Celsius */
    uint32_t free_heap;             /**< Free heap memory in bytes */
    uint32_t min_free_heap;         /**< Minimum free heap since boot */
    uint32_t stack_high_water_mark; /**< Stack high water mark */
    uint32_t reset_reason;          /**< System reset reason */
    uint32_t error_count;           /**< Total error count */
} sdk_system_status_t;

/**
 * @brief Initialize the SDK
 * 
 * This function must be called before using any SDK functionality.
 * It initializes all SDK subsystems.
 * 
 * @param config System configuration (can be NULL for defaults)
 * @param init_flags Bitmask of subsystems to initialize
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_init(const sdk_system_config_t *config, uint32_t init_flags);

/**
 * @brief Deinitialize the SDK
 * 
 * This function deinitializes all SDK subsystems and releases resources.
 * 
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_deinit(void);

/**
 * @brief Get SDK version information
 * 
 * @param version Pointer to store version information
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_version(sdk_version_t *version);

/**
 * @brief Get system status
 * 
 * @param status Pointer to store system status
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_system_status(sdk_system_status_t *status);

/**
 * @brief Reset the system
 * 
 * Performs a software reset of the entire system.
 * 
 * @return This function does not return
 */
void sdk_system_reset(void);

/**
 * @brief Enter sleep mode
 * 
 * @param sleep_time_ms Time to sleep in milliseconds (0 for indefinite)
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_enter_sleep(uint32_t sleep_time_ms);

/**
 * @brief Wake from sleep
 * 
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_wake_from_sleep(void);

/**
 * @brief Get device unique identifier
 * 
 * @param buffer Buffer to store identifier
 * @param buffer_size Size of buffer in bytes
 * @return Actual identifier size in bytes, or negative error code
 */
int sdk_get_device_id(uint8_t *buffer, size_t buffer_size);

/**
 * @brief Get device serial number
 * 
 * @return Device serial number, or negative error code
 */
int32_t sdk_get_serial_number(void);

/**
 * @brief Get device model
 * 
 * @param buffer Buffer to store model string
 * @param buffer_size Size of buffer in bytes
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_device_model(char *buffer, size_t buffer_size);

/**
 * @brief Get device manufacturer
 * 
 * @param buffer Buffer to store manufacturer string
 * @param buffer_size Size of buffer in bytes
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_device_manufacturer(char *buffer, size_t buffer_size);

/**
 * @brief Get device firmware version
 * 
 * @param buffer Buffer to store version string
 * @param buffer_size Size of buffer in bytes
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_firmware_version(char *buffer, size_t buffer_size);

/**
 * @brief Get device hardware version
 * 
 * @param buffer Buffer to store hardware version string
 * @param buffer_size Size of buffer in bytes
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_hardware_version(char *buffer, size_t buffer_size);

/**
 * @brief Register system event handler
 * 
 * @param event_type Event type (implementation specific)
 * @param handler Event handler function
 * @param context Handler context
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_register_event_handler(uint32_t event_type,
                                       void (*handler)(void *context, const void *event_data),
                                       void *context);

/**
 * @brief Unregister system event handler
 * 
 * @param event_type Event type
 * @param handler Event handler function
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_unregister_event_handler(uint32_t event_type,
                                         void (*handler)(void *context, const void *event_data));

/**
 * @brief Trigger system event
 * 
 * @param event_type Event type
 * @param event_data Event data (can be NULL)
 * @param data_size Size of event data
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_trigger_event(uint32_t event_type,
                              const void *event_data,
                              size_t data_size);

/**
 * @brief Get system time
 * 
 * @return System time in milliseconds since boot
 */
uint32_t sdk_get_system_time(void);

/**
 * @brief Delay for specified milliseconds (blocking)
 * 
 * @param ms Number of milliseconds to delay
 */
void sdk_delay_ms(uint32_t ms);

/**
 * @brief Delay for specified microseconds (blocking)
 * 
 * @param us Number of microseconds to delay
 */
void sdk_delay_us(uint32_t us);

/**
 * @brief Get random number
 * 
 * @return Random 32-bit number
 */
uint32_t sdk_get_random(void);

/**
 * @brief Get random bytes
 * 
 * @param buffer Buffer to store random bytes
 * @param size Number of random bytes to generate
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_random_bytes(uint8_t *buffer, size_t size);

/**
 * @brief Calculate CRC32
 * 
 * @param data Data to calculate CRC for
 * @param size Size of data in bytes
 * @return CRC32 value
 */
uint32_t sdk_calculate_crc32(const void *data, size_t size);

/**
 * @brief Calculate checksum (simple sum)
 * 
 * @param data Data to calculate checksum for
 * @param size Size of data in bytes
 * @return 8-bit checksum
 */
uint8_t sdk_calculate_checksum(const void *data, size_t size);

/**
 * @brief Enable debug output
 * 
 * @param enable true to enable, false to disable
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_enable_debug(bool enable);

/**
 * @brief Set debug output level
 * 
 * @param level Debug level (0=off, 1=errors, 2=warnings, 3=info, 4=debug)
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_set_debug_level(uint8_t level);

/**
 * @brief Get debug output level
 * 
 * @return Current debug level
 */
uint8_t sdk_get_debug_level(void);

/**
 * @brief Print debug message
 * 
 * @param format Format string (printf-style)
 * @param ... Format arguments
 */
void sdk_debug_printf(const char *format, ...);

/**
 * @brief Dump memory to debug output
 * 
 * @param address Memory address
 * @param size Number of bytes to dump
 * @param label Label for the memory dump
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_debug_dump_memory(uint32_t address, size_t size, const char *label);

/**
 * @brief Get system configuration
 * 
 * @param config Pointer to store configuration
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_get_system_config(sdk_system_config_t *config);

/**
 * @brief Update system configuration
 * 
 * @param config New configuration
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_update_system_config(const sdk_system_config_t *config);

/**
 * @brief Save configuration to persistent storage
 * 
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_save_configuration(void);

/**
 * @brief Load configuration from persistent storage
 * 
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_load_configuration(void);

/**
 * @brief Factory reset
 * 
 * Restores all configuration to factory defaults.
 * 
 * @return SDK_OK on success, error code on failure
 */
sdk_error_t sdk_factory_reset(void);

/**
 * @brief Get SDK capabilities
 * 
 * @return Bitmask of SDK capabilities
 */
uint32_t sdk_get_capabilities(void);

/**
 * @brief SDK capability flags
 */
#define SDK_CAP_DISPLAY            (1 << 0)    /**< Display support */
#define SDK_CAP_BLE                (1 << 1)    /**< BLE support */
#define SDK_CAP_FLASH              (1 << 2)    /**< Flash support */
#define SDK_CAP_BATTERY_MONITOR    (1 << 3)    /**< Battery monitoring */
#define SDK_CAP_TEMPERATURE        (1 << 4)    /**< Temperature sensing */
#define SDK_CAP_RTC                (1 << 5)    /**< Real-time clock */
#define SDK_CAP_SLEEP_MODES        (1 << 6)    /**< Sleep modes */
#define SDK_CAP_DEBUG              (1 << 7)    /**< Debug features */
#define SDK_CAP_SECURITY           (1 << 8)    /**< Security features */
#define SDK_CAP_CRYPTO             (1 << 9)    /**< Cryptography */
#define SDK_CAP_OTA                (1 << 10)   /**< Over-the-air updates */
#define SDK_CAP_FILE_SYSTEM        (1 << 11)   /**< File system */
#define SDK_CAP_NETWORK            (1 << 12)   /**< Network connectivity */
#define SDK_CAP_USB                (1 << 13)   /**< USB connectivity */
#define SDK_CAP_SD_CARD            (1 << 14)   /**< SD card support */
#define SDK_CAP_AUDIO              (1 << 15)   /**< Audio support */

/**
 * @brief System event types
 */
#define SDK_EVENT_SYSTEM_START     0x00000001  /**< System started */
#define SDK_EVENT_SYSTEM_SLEEP     0x00000002  /**< System entering sleep */
#define SDK_EVENT_SYSTEM_WAKE      0x00000003  /**< System waking from sleep */
#define SDK_EVENT_BATTERY_LOW      0x00000004  /**< Battery low */
#define SDK_EVENT_BATTERY_CRITICAL 0x00000005  /**< Battery critical */
#define SDK_EVENT_TEMPERATURE_HIGH 0x00000006  /**< Temperature high */
#define SDK_EVENT_TEMPERATURE_LOW  0x00000007  /**< Temperature low */
#define SDK_EVENT_BLE_CONNECTED    0x00000008  /**< BLE connected */
#define SDK_EVENT_BLE_DISCONNECTED 0x00000009  /**< BLE disconnected */
#define SDK_EVENT_DISPLAY_UPDATE   0x0000000A  /**< Display update complete */
#define SDK_EVENT_FLASH_OPERATION  0x0000000B  /**< Flash operation complete */
#define SDK_EVENT_ERROR            0x0000000C  /**< Error occurred */
#define SDK_EVENT_WARNING          0x0000000D  /**< Warning occurred */
#define SDK_EVENT_USER_BUTTON      0x0000000E  /**< User button pressed */

/** @} */ // end of ses_sdk group

#ifdef __cplusplus
}
#endif

#endif /* SES_SDK_H */