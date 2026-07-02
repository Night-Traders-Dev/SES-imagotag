/**
 * @file hal.h
 * @brief Hardware Abstraction Layer - Main Header
 * 
 * This is the main header file for the Hardware Abstraction Layer (HAL).
 * It includes all HAL modules and provides system-wide HAL functionality.
 */

#ifndef HAL_H
#define HAL_H

#include "hal/hal_gpio.h"
#include "hal/hal_spi.h"
#include "hal/hal_timer.h"
#include "hal/hal_rtc.h"
#include "hal/hal_power.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal Hardware Abstraction Layer
 * @{
 */

/**
 * @brief HAL version information
 */
typedef struct {
    uint8_t major;      /**< Major version number */
    uint8_t minor;      /**< Minor version number */
    uint8_t patch;      /**< Patch version number */
    uint32_t build;     /**< Build number */
    const char *date;   /**< Build date string */
    const char *time;   /**< Build time string */
} hal_version_t;

/**
 * @brief HAL system configuration
 */
typedef struct {
    uint32_t system_clock_hz;      /**< System clock frequency in Hz */
    uint32_t peripheral_clock_hz;  /**< Peripheral clock frequency in Hz */
    uint32_t flash_latency;        /**< Flash latency in wait states */
    bool enable_fpu;               /**< Enable Floating Point Unit */
    bool enable_cache;             /**< Enable cache */
    bool enable_mpu;               /**< Enable Memory Protection Unit */
} hal_system_config_t;

/**
 * @brief HAL initialization flags
 */
typedef enum {
    HAL_INIT_FLAG_NONE = 0,
    HAL_INIT_FLAG_GPIO = (1 << 0),
    HAL_INIT_FLAG_SPI = (1 << 1),
    HAL_INIT_FLAG_TIMER = (1 << 2),
    HAL_INIT_FLAG_RTC = (1 << 3),
    HAL_INIT_FLAG_POWER = (1 << 4),
    HAL_INIT_FLAG_ALL = 0xFFFF
} hal_init_flag_t;

/**
 * @brief HAL error codes
 */
typedef enum {
    HAL_OK = 0,                     /**< Operation successful */
    HAL_ERROR_INIT_FAILED = -1,     /**< Initialization failed */
    HAL_ERROR_NOT_INITIALIZED = -2, /**< HAL not initialized */
    HAL_ERROR_INVALID_CONFIG = -3,  /**< Invalid configuration */
    HAL_ERROR_HARDWARE = -4,        /**< Hardware error */
    HAL_ERROR_TIMEOUT = -5,         /**< Operation timeout */
    HAL_ERROR_BUSY = -6,            /**< Resource busy */
    HAL_ERROR_NO_MEMORY = -7,       /**< Memory allocation failed */
    HAL_ERROR_INVALID_PARAM = -8,   /**< Invalid parameter */
    HAL_ERROR_UNSUPPORTED = -9      /**< Unsupported operation */
} hal_error_t;

/**
 * @brief Initialize the Hardware Abstraction Layer
 * 
 * This function must be called before using any HAL functionality.
 * It initializes all HAL subsystems.
 * 
 * @param config System configuration (can be NULL for defaults)
 * @param init_flags Bitmask of subsystems to initialize
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_init(const hal_system_config_t *config, uint32_t init_flags);

/**
 * @brief Deinitialize the Hardware Abstraction Layer
 * 
 * This function deinitializes all HAL subsystems and releases resources.
 * 
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_deinit(void);

/**
 * @brief Get HAL version information
 * 
 * @param version Pointer to store version information
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_get_version(hal_version_t *version);

/**
 * @brief Get system clock frequency
 * 
 * @return System clock frequency in Hz
 */
uint32_t hal_get_system_clock(void);

/**
 * @brief Get peripheral clock frequency
 * 
 * @return Peripheral clock frequency in Hz
 */
uint32_t hal_get_peripheral_clock(void);

/**
 * @brief Delay for specified microseconds (blocking)
 * 
 * @param us Number of microseconds to delay
 */
void hal_delay_us(uint32_t us);

/**
 * @brief Delay for specified milliseconds (blocking)
 * 
 * @param ms Number of milliseconds to delay
 */
void hal_delay_ms(uint32_t ms);

/**
 * @brief Get system tick count
 * 
 * Returns a millisecond counter that increments continuously.
 * 
 * @return Current tick count in milliseconds
 */
uint32_t hal_get_tick(void);

/**
 * @brief Reset the system
 * 
 * This function performs a software reset of the entire system.
 */
void hal_system_reset(void);

/**
 * @brief Enter critical section
 * 
 * Disables interrupts to enter a critical section.
 * Returns the previous interrupt state.
 * 
 * @return Previous interrupt state (to be used with hal_exit_critical)
 */
uint32_t hal_enter_critical(void);

/**
 * @brief Exit critical section
 * 
 * Restores interrupt state after a critical section.
 * 
 * @param state Previous interrupt state from hal_enter_critical
 */
void hal_exit_critical(uint32_t state);

/**
 * @brief Enable interrupts globally
 */
void hal_enable_interrupts(void);

/**
 * @brief Disable interrupts globally
 */
void hal_disable_interrupts(void);

/**
 * @brief Get unique device identifier
 * 
 * @param buffer Buffer to store identifier (must be at least 12 bytes)
 * @param buffer_size Size of buffer in bytes
 * @return Actual size of identifier in bytes, or negative error code
 */
int hal_get_device_id(uint8_t *buffer, size_t buffer_size);

/**
 * @brief Get device temperature
 * 
 * @return Temperature in degrees Celsius, or negative error code
 */
int32_t hal_get_temperature(void);

/**
 * @brief Get device supply voltage
 * 
 * @return Supply voltage in millivolts, or negative error code
 */
int32_t hal_get_supply_voltage(void);

/**
 * @brief Check if device is in debug mode
 * 
 * @return true if debugger is connected, false otherwise
 */
bool hal_is_debug_mode(void);

/**
 * @brief Set system clock source
 * 
 * @param source Clock source (implementation specific)
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_set_clock_source(uint32_t source);

/**
 * @brief Configure clock tree
 * 
 * @param config Clock configuration (implementation specific)
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_configure_clock(const void *config);

/**
 * @brief Get clock tree configuration
 * 
 * @param config Buffer to store configuration
 * @param config_size Size of configuration buffer
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_get_clock_config(void *config, size_t config_size);

/**
 * @brief Enable clock for peripheral
 * 
 * @param peripheral Peripheral identifier (implementation specific)
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_enable_peripheral_clock(uint32_t peripheral);

/**
 * @brief Disable clock for peripheral
 * 
 * @param peripheral Peripheral identifier (implementation specific)
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_disable_peripheral_clock(uint32_t peripheral);

/**
 * @brief Reset peripheral
 * 
 * @param peripheral Peripheral identifier (implementation specific)
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_reset_peripheral(uint32_t peripheral);

/**
 * @brief Register system event handler
 * 
 * @param event Event type (implementation specific)
 * @param handler Event handler function
 * @param context Handler context
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_register_event_handler(uint32_t event, 
                                       void (*handler)(void *context),
                                       void *context);

/**
 * @brief Unregister system event handler
 * 
 * @param event Event type
 * @param handler Event handler function
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_unregister_event_handler(uint32_t event,
                                         void (*handler)(void *context));

/**
 * @brief Trigger system event
 * 
 * @param event Event type
 * @param data Event data
 * @param data_size Size of event data
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_trigger_event(uint32_t event, const void *data, size_t data_size);

/**
 * @brief Get HAL capabilities
 * 
 * Returns a bitmask of supported HAL features.
 * 
 * @return Bitmask of capabilities
 */
uint32_t hal_get_capabilities(void);

/**
 * @brief HAL capability flags
 */
#define HAL_CAP_GPIO          (1 << 0)    /**< GPIO support */
#define HAL_CAP_SPI           (1 << 1)    /**< SPI support */
#define HAL_CAP_I2C           (1 << 2)    /**< I2C support */
#define HAL_CAP_UART          (1 << 3)    /**< UART support */
#define HAL_CAP_TIMER         (1 << 4)    /**< Timer support */
#define HAL_CAP_RTC           (1 << 5)    /**< RTC support */
#define HAL_CAP_POWER         (1 << 6)    /**< Power management support */
#define HAL_CAP_ADC           (1 << 7)    /**< ADC support */
#define HAL_CAP_DAC           (1 << 8)    /**< DAC support */
#define HAL_CAP_DMA           (1 << 9)    /**< DMA support */
#define HAL_CAP_FLASH         (1 << 10)   /**< Flash memory support */
#define HAL_CAP_CRC           (1 << 11)   /**< CRC calculation support */
#define HAL_CAP_RNG           (1 << 12)   /**< Random number generator support */
#define HAL_CAP_CRYPTO        (1 << 13)   /**< Cryptography support */
#define HAL_CAP_USB           (1 << 14)   /**< USB support */
#define HAL_CAP_CAN           (1 << 15)   /**< CAN support */
#define HAL_CAP_SDIO          (1 << 16)   /**< SDIO support */
#define HAL_CAP_ETH           (1 << 17)   /**< Ethernet support */

/**
 * @brief Platform-specific HAL functions
 * 
 * These functions are implemented differently for each platform.
 * Applications should use the generic HAL functions instead.
 */

/**
 * @brief Platform-specific initialization
 * 
 * @param platform_config Platform-specific configuration
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_platform_init(const void *platform_config);

/**
 * @brief Platform-specific deinitialization
 * 
 * @return HAL_OK on success, error code on failure
 */
hal_error_t hal_platform_deinit(void);

/**
 * @brief Get platform-specific information
 * 
 * @param info_type Type of information requested
 * @param buffer Buffer to store information
 * @param buffer_size Size of buffer
 * @return Actual size of information, or negative error code
 */
int hal_platform_get_info(uint32_t info_type, void *buffer, size_t buffer_size);

/** @} */ // end of hal group

#ifdef __cplusplus
}
#endif

#endif /* HAL_H */