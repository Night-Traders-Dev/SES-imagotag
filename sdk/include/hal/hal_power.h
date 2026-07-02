/**
 * @file hal_power.h
 * @brief Power Management Hardware Abstraction Layer
 * 
 * This module provides a hardware-independent interface for power management.
 */

#ifndef HAL_POWER_H
#define HAL_POWER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal_power Power Management HAL
 * @{
 */

/**
 * @brief Power mode definitions
 */
typedef enum {
    POWER_MODE_ACTIVE = 0,      /**< Full power, all peripherals active */
    POWER_MODE_IDLE,            /**< CPU sleeping, peripherals active */
    POWER_MODE_SLEEP,           /**< Deep sleep, some peripherals active */
    POWER_MODE_STOP,            /**< Stop mode, minimal power consumption */
    POWER_MODE_STANDBY,         /**< Standby mode, lowest power consumption */
    POWER_MODE_SHUTDOWN         /**< Shutdown mode, power domain off */
} power_mode_t;

/**
 * @brief Power domain definitions
 */
typedef enum {
    POWER_DOMAIN_CORE = 0,      /**< CPU core and memory */
    POWER_DOMAIN_PERIPHERALS,   /**< General peripherals */
    POWER_DOMAIN_BLE,           /**< BLE radio */
    POWER_DOMAIN_DISPLAY,        /**< Display subsystem */
    POWER_DOMAIN_SENSORS,       /**< Sensors */
    POWER_DOMAIN_DEBUG,         /**< Debug interface */
    POWER_DOMAIN_ALL            /**< All power domains */
} power_domain_t;

/**
 * @brief Wakeup source definitions
 */
typedef enum {
    WAKEUP_SOURCE_RTC = 0,      /**< RTC alarm */
    WAKEUP_SOURCE_GPIO,         /**< GPIO interrupt */
    WAKEUP_SOURCE_BLE,          /**< BLE event */
    WAKEUP_SOURCE_TIMER,        /**< Timer interrupt */
    WAKEUP_SOURCE_ADC,          /**< ADC conversion complete */
    WAKEUP_SOURCE_COMPARATOR,   /**< Comparator output */
    WAKEUP_SOURCE_USB,          /**< USB resume */
    WAKEUP_SOURCE_TAMPER        /**< Tamper detection */
} wakeup_source_t;

/**
 * @brief Voltage regulator mode
 */
typedef enum {
    VOLTAGE_REGULATOR_MAIN = 0, /**< Main regulator (higher power) */
    VOLTAGE_REGULATOR_LOW_POWER, /**< Low power regulator */
    VOLTAGE_REGULATOR_OVERDRIVE  /**< Overdrive mode (higher performance) */
} voltage_regulator_mode_t;

/**
 * @brief Power callback function type
 */
typedef void (*power_callback_t)(power_mode_t new_mode, 
                                 power_mode_t old_mode,
                                 void *context);

/**
 * @brief Wakeup callback function type
 */
typedef void (*wakeup_callback_t)(wakeup_source_t source, void *context);

/**
 * @brief Power configuration structure
 */
typedef struct {
    voltage_regulator_mode_t regulator_mode; /**< Voltage regulator mode */
    uint32_t core_voltage_mv;                /**< Core voltage in millivolts */
    uint32_t peripheral_voltage_mv;         /**< Peripheral voltage in millivolts */
    bool enable_brownout_detection;          /**< Enable brownout detection */
    uint32_t brownout_threshold_mv;          /**< Brownout threshold voltage */
} power_config_t;

/**
 * @brief Wakeup configuration structure
 */
typedef struct {
    wakeup_source_t source;                  /**< Wakeup source */
    uint32_t parameter;                      /**< Source-specific parameter */
    wakeup_callback_t callback;              /**< Wakeup callback (can be NULL) */
    void *context;                           /**< Callback context */
} wakeup_config_t;

/**
 * @brief Power statistics structure
 */
typedef struct {
    uint64_t total_active_time_ms;           /**< Total time in active mode */
    uint64_t total_sleep_time_ms;            /**< Total time in sleep modes */
    uint32_t wakeup_count;                   /**< Number of wakeups */
    uint32_t deepest_sleep_entered;          /**< Deepest sleep mode entered */
    uint32_t average_current_ua;             /**< Average current consumption */
    uint32_t peak_current_ma;                /**< Peak current consumption */
} power_statistics_t;

/**
 * @brief Initialize power management subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_init_system(void);

/**
 * @brief Deinitialize power management subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_deinit_system(void);

/**
 * @brief Configure power management
 * 
 * @param config Pointer to power configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_power_configure(const power_config_t *config);

/**
 * @brief Get current power configuration
 * 
 * @param config Pointer to store configuration
 * @return 0 on success, negative error code on failure
 */
int hal_power_get_config(power_config_t *config);

/**
 * @brief Enter power mode
 * 
 * @param mode Power mode to enter
 * @return 0 on success, negative error code on failure
 */
int hal_power_enter_mode(power_mode_t mode);

/**
 * @brief Get current power mode
 * 
 * @return Current power mode
 */
power_mode_t hal_power_get_current_mode(void);

/**
 * @brief Register power mode change callback
 * 
 * @param callback Callback function
 * @param context Callback context
 * @return 0 on success, negative error code on failure
 */
int hal_power_register_mode_callback(power_callback_t callback, void *context);

/**
 * @brief Unregister power mode change callback
 * 
 * @param callback Callback function to unregister
 * @return 0 on success, negative error code on failure
 */
int hal_power_unregister_mode_callback(power_callback_t callback);

/**
 * @brief Enable power domain
 * 
 * @param domain Power domain to enable
 * @return 0 on success, negative error code on failure
 */
int hal_power_enable_domain(power_domain_t domain);

/**
 * @brief Disable power domain
 * 
 * @param domain Power domain to disable
 * @return 0 on success, negative error code on failure
 */
int hal_power_disable_domain(power_domain_t domain);

/**
 * @brief Check if power domain is enabled
 * 
 * @param domain Power domain to check
 * @return true if enabled, false otherwise
 */
bool hal_power_is_domain_enabled(power_domain_t domain);

/**
 * @brief Configure wakeup source
 * 
 * @param config Pointer to wakeup configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_power_configure_wakeup(const wakeup_config_t *config);

/**
 * @brief Enable wakeup source
 * 
 * @param source Wakeup source to enable
 * @return 0 on success, negative error code on failure
 */
int hal_power_enable_wakeup(wakeup_source_t source);

/**
 * @brief Disable wakeup source
 * 
 * @param source Wakeup source to disable
 * @return 0 on success, negative error code on failure
 */
int hal_power_disable_wakeup(wakeup_source_t source);

/**
 * @brief Clear wakeup flag
 * 
 * @param source Wakeup source to clear flag for
 * @return 0 on success, negative error code on failure
 */
int hal_power_clear_wakeup_flag(wakeup_source_t source);

/**
 * @brief Get wakeup source that caused wakeup
 * 
 * @return Wakeup source that caused wakeup
 */
wakeup_source_t hal_power_get_wakeup_source(void);

/**
 * @brief Get battery voltage
 * 
 * @return Battery voltage in millivolts, or negative error code
 */
int32_t hal_power_get_battery_voltage(void);

/**
 * @brief Get supply voltage
 * 
 * @return Supply voltage in millivolts, or negative error code
 */
int32_t hal_power_get_supply_voltage(void);

/**
 * @brief Get core voltage
 * 
 * @return Core voltage in millivolts, or negative error code
 */
int32_t hal_power_get_core_voltage(void);

/**
 * @brief Get current consumption
 * 
 * @return Current consumption in microamperes, or negative error code
 */
int32_t hal_power_get_current_consumption(void);

/**
 * @brief Check if battery is low
 * 
 * @return true if battery voltage is below threshold
 */
bool hal_power_is_battery_low(void);

/**
 * @brief Set battery low threshold
 * 
 * @param threshold_mv Threshold voltage in millivolts
 * @return 0 on success, negative error code on failure
 */
int hal_power_set_battery_low_threshold(uint32_t threshold_mv);

/**
 * @brief Get power statistics
 * 
 * @param stats Pointer to store statistics
 * @return 0 on success, negative error code on failure
 */
int hal_power_get_statistics(power_statistics_t *stats);

/**
 * @brief Reset power statistics
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_reset_statistics(void);

/**
 * @brief Estimate remaining battery life
 * 
 * @param battery_capacity_mah Battery capacity in milliampere-hours
 * @return Estimated remaining life in hours, or negative error code
 */
int32_t hal_power_estimate_battery_life(uint32_t battery_capacity_mah);

/**
 * @brief Enable brownout detection
 * 
 * @param threshold_mv Brownout threshold voltage in millivolts
 * @return 0 on success, negative error code on failure
 */
int hal_power_enable_brownout_detection(uint32_t threshold_mv);

/**
 * @brief Disable brownout detection
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_disable_brownout_detection(void);

/**
 * @brief Check if brownout occurred
 * 
 * @return true if brownout occurred since last check
 */
bool hal_power_has_brownout_occurred(void);

/**
 * @brief Clear brownout flag
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_clear_brownout_flag(void);

/**
 * @brief Set voltage scaling
 * 
 * @param scaling Scaling factor (implementation specific)
 * @return 0 on success, negative error code on failure
 */
int hal_power_set_voltage_scaling(uint8_t scaling);

/**
 * @brief Get maximum allowed clock frequency for current voltage
 * 
 * @return Maximum clock frequency in Hz, or negative error code
 */
int32_t hal_power_get_max_clock_frequency(void);

/**
 * @brief Enable power monitor
 * 
 * @param sample_rate_hz Sample rate in Hz
 * @return 0 on success, negative error code on failure
 */
int hal_power_enable_monitor(uint32_t sample_rate_hz);

/**
 * @brief Disable power monitor
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_power_disable_monitor(void);

/**
 * @brief Get power monitor readings
 * 
 * @param voltage_mv Pointer to store voltage reading
 * @param current_ua Pointer to store current reading
 * @param power_uw Pointer to store power reading
 * @return 0 on success, negative error code on failure
 */
int hal_power_get_monitor_readings(uint32_t *voltage_mv,
                                  uint32_t *current_ua,
                                  uint32_t *power_uw);

/**
 * @brief Power error codes
 */
typedef enum {
    POWER_OK = 0,                       /**< Operation successful */
    POWER_ERROR_NOT_INITIALIZED = -1,   /**< Power subsystem not initialized */
    POWER_ERROR_INVALID_MODE = -2,      /**< Invalid power mode */
    POWER_ERROR_INVALID_CONFIG = -3,    /**< Invalid configuration */
    POWER_ERROR_DOMAIN_BUSY = -4,       /**< Power domain busy */
    POWER_ERROR_VOLTAGE = -5,           /**< Voltage error */
    POWER_ERROR_CURRENT = -6,           /**< Current limit exceeded */
    POWER_ERROR_TEMPERATURE = -7,       /**< Temperature limit exceeded */
    POWER_ERROR_HARDWARE = -8,          /**< Hardware error */
    POWER_ERROR_NO_MEMORY = -9,         /**< Memory allocation failed */
    POWER_ERROR_INVALID_PARAM = -10     /**< Invalid parameter */
} power_error_t;

/** @} */ // end of hal_power group

#ifdef __cplusplus
}
#endif

#endif /* HAL_POWER_H */