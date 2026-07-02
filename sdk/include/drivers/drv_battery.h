/**
 * @file drv_battery.h
 * @brief Battery Monitor Driver
 * 
 * This module provides a hardware-independent interface for monitoring
 * battery status on the SES-imagotag E300 device.
 */

#ifndef DRV_BATTERY_H
#define DRV_BATTERY_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup drv_battery Battery Driver
 * @{
 */

/**
 * @brief Battery chemistry types
 */
typedef enum {
    BATTERY_CHEMISTRY_LIPO = 0,     /**< Lithium Polymer */
    BATTERY_CHEMISTRY_LION,          /**< Lithium Ion */
    BATTERY_CHEMISTRY_LIFEPO4,       /**< Lithium Iron Phosphate */
    BATTERY_CHEMISTRY_NIMH,          /**< Nickel Metal Hydride */
    BATTERY_CHEMISTRY_NICD,          /**< Nickel Cadmium */
    BATTERY_CHEMISTRY_ALKALINE,      /**< Alkaline */
    BATTERY_CHEMISTRY_CR2477         /**< CR2477 coin cell (specific to E300) */
} battery_chemistry_t;

/**
 * @brief Battery charging status
 */
typedef enum {
    BATTERY_CHARGING_IDLE = 0,       /**< Not charging */
    BATTERY_CHARGING_PRECHARGE,      /**< Pre-charging phase */
    BATTERY_CHARGING_FAST,           /**< Fast charging */
    BATTERY_CHARGING_TOPPING,        /**< Topping charge */
    BATTERY_CHARGING_COMPLETE,       /**< Charging complete */
    BATTERY_CHARGING_FAULT           /**< Charging fault */
} battery_charging_status_t;

/**
 * @brief Battery health status
 */
typedef enum {
    BATTERY_HEALTH_GOOD = 0,         /**< Good condition */
    BATTERY_HEALTH_OVERHEAT,         /**< Overheated */
    BATTERY_HEALTH_DEAD,             /**< Dead battery */
    BATTERY_HEALTH_OVER_VOLTAGE,     /**< Over voltage */
    BATTERY_HEALTH_UNSPEC_FAILURE,   /**< Unspecified failure */
    BATTERY_HEALTH_COLD              /**< Too cold */
} battery_health_t;

/**
 * @brief Battery configuration
 */
typedef struct {
    battery_chemistry_t chemistry;    /**< Battery chemistry type */
    uint32_t capacity_mah;            /**< Battery capacity in mAh */
    uint32_t nominal_voltage_mv;      /**< Nominal voltage in mV */
    uint32_t max_voltage_mv;          /**< Maximum voltage in mV */
    uint32_t min_voltage_mv;          /**< Minimum voltage in mV */
    uint32_t cutoff_voltage_mv;       /**< Cutoff voltage in mV */
    uint32_t charge_current_ma;       /**< Charge current in mA */
    uint32_t discharge_current_ma;    /**< Maximum discharge current in mA */
    bool temperature_compensation;    /**< Enable temperature compensation */
} battery_config_t;

/**
 * @brief Battery status
 */
typedef struct {
    uint32_t voltage_mv;              /**< Current voltage in mV */
    int32_t current_ua;               /**< Current in uA (positive = discharging) */
    int8_t temperature_c;             /**< Temperature in °C */
    uint8_t state_of_charge;          /**< State of charge in percent (0-100) */
    uint8_t state_of_health;          /**< State of health in percent (0-100) */
    battery_charging_status_t charging_status; /**< Charging status */
    battery_health_t health;          /**< Battery health */
    uint32_t remaining_capacity_mah;  /**< Remaining capacity in mAh */
    uint32_t full_charge_capacity_mah; /**< Full charge capacity in mAh */
    uint32_t time_to_empty_minutes;   /**< Time to empty in minutes */
    uint32_t time_to_full_minutes;    /**< Time to full charge in minutes */
    uint32_t cycle_count;             /**< Charge/discharge cycle count */
} battery_status_t;

/**
 * @brief Battery alarm configuration
 */
typedef struct {
    uint32_t low_voltage_threshold_mv;    /**< Low voltage alarm threshold */
    uint32_t high_voltage_threshold_mv;   /**< High voltage alarm threshold */
    int32_t overcurrent_threshold_ua;     /**< Overcurrent alarm threshold */
    int8_t low_temperature_threshold_c;   /**< Low temperature alarm threshold */
    int8_t high_temperature_threshold_c;  /**< High temperature alarm threshold */
    uint8_t low_soc_threshold;            /**< Low state of charge threshold */
} battery_alarm_config_t;

/**
 * @brief Battery callback function type
 */
typedef void (*battery_callback_t)(uint32_t alarm_flags, void *context);

/**
 * @brief Battery statistics
 */
typedef struct {
    uint32_t total_discharge_mah;     /**< Total discharge in mAh */
    uint32_t total_charge_mah;        /**< Total charge in mAh */
    uint32_t min_voltage_mv;          /**< Minimum voltage recorded */
    uint32_t max_voltage_mv;          /**< Maximum voltage recorded */
    int8_t min_temperature_c;         /**< Minimum temperature recorded */
    int8_t max_temperature_c;         /**< Maximum temperature recorded */
    uint32_t max_discharge_current_ma; /**< Maximum discharge current */
    uint32_t max_charge_current_ma;   /**< Maximum charge current */
    uint32_t deep_discharge_count;    /**< Number of deep discharges */
    uint32_t overcharge_count;        /**< Number of overcharges */
    uint32_t overcurrent_count;       /**< Number of overcurrent events */
    uint64_t total_operating_time_s;  /**< Total operating time in seconds */
} battery_statistics_t;

/**
 * @brief Battery error codes
 */
typedef enum {
    BATTERY_OK = 0,                     /**< Operation successful */
    BATTERY_ERROR_NOT_INITIALIZED = -1, /**< Battery monitor not initialized */
    BATTERY_ERROR_INVALID_CONFIG = -2,  /**< Invalid configuration */
    BATTERY_ERROR_HARDWARE = -3,        /**< Hardware error */
    BATTERY_ERROR_COMMUNICATION = -4,   /**< Communication error */
    BATTERY_ERROR_CALIBRATION = -5,     /**< Calibration error */
    BATTERY_ERROR_TIMEOUT = -6,         /**< Operation timeout */
    BATTERY_ERROR_NO_MEMORY = -7,       /**< Memory allocation failed */
    BATTERY_ERROR_INVALID_PARAM = -8    /**< Invalid parameter */
} battery_error_t;

/**
 * @brief Initialize battery monitor
 * 
 * @param config Battery configuration (can be NULL for defaults)
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_init(const battery_config_t *config);

/**
 * @brief Deinitialize battery monitor
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_deinit(void);

/**
 * @brief Get battery status
 * 
 * @param status Pointer to store battery status
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_get_status(battery_status_t *status);

/**
 * @brief Get battery voltage
 * 
 * @return Voltage in millivolts, or negative error code
 */
int32_t battery_get_voltage(void);

/**
 * @brief Get battery current
 * 
 * @return Current in microamperes (positive = discharging), or negative error code
 */
int32_t battery_get_current(void);

/**
 * @brief Get battery temperature
 * 
 * @return Temperature in degrees Celsius, or negative error code
 */
int8_t battery_get_temperature(void);

/**
 * @brief Get battery state of charge
 * 
 * @return State of charge in percent (0-100), or negative error code
 */
int8_t battery_get_state_of_charge(void);

/**
 * @brief Get battery state of health
 * 
 * @return State of health in percent (0-100), or negative error code
 */
int8_t battery_get_state_of_health(void);

/**
 * @brief Check if battery is charging
 * 
 * @return true if charging, false otherwise
 */
bool battery_is_charging(void);

/**
 * @brief Check if battery is fully charged
 * 
 * @return true if fully charged, false otherwise
 */
bool battery_is_fully_charged(void);

/**
 * @brief Check if battery is low
 * 
 * @return true if battery voltage is below low threshold
 */
bool battery_is_low(void);

/**
 * @brief Check if battery is critically low
 * 
 * @return true if battery voltage is below critical threshold
 */
bool battery_is_critically_low(void);

/**
 * @brief Estimate remaining battery life
 * 
 * @param average_current_ua Average current consumption in µA
 * @return Remaining life in hours, or negative error code
 */
int32_t battery_estimate_remaining_life(int32_t average_current_ua);

/**
 * @brief Configure battery alarms
 * 
 * @param config Alarm configuration
 * @param callback Callback function for alarms (can be NULL)
 * @param context Callback context
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_configure_alarms(const battery_alarm_config_t *config,
                                         battery_callback_t callback,
                                         void *context);

/**
 * @brief Enable battery alarms
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_enable_alarms(void);

/**
 * @brief Disable battery alarms
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_disable_alarms(void);

/**
 * @brief Get active alarm flags
 * 
 * @return Bitmask of active alarms
 */
uint32_t battery_get_alarm_flags(void);

/**
 * @brief Clear alarm flags
 * 
 * @param flags Flags to clear
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_clear_alarm_flags(uint32_t flags);

/**
 * @brief Calibrate battery monitor
 * 
 * @param known_voltage_mv Known voltage reference in mV
 * @param known_current_ua Known current reference in µA
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_calibrate(uint32_t known_voltage_mv,
                                  int32_t known_current_ua);

/**
 * @brief Reset battery fuel gauge
 * 
 * Resets the fuel gauge to 100% state of charge.
 * Should be called when battery is replaced or fully charged.
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_reset_fuel_gauge(void);

/**
 * @brief Learn battery parameters
 * 
 * Performs a learning cycle to determine battery characteristics.
 * Battery should be fully charged before calling this function.
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_learn_parameters(void);

/**
 * @brief Set battery capacity
 * 
 * @param capacity_mah Battery capacity in mAh
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_set_capacity(uint32_t capacity_mah);

/**
 * @brief Get battery capacity
 * 
 * @return Battery capacity in mAh, or negative error code
 */
int32_t battery_get_capacity(void);

/**
 * @brief Get battery cycle count
 * 
 * @return Charge/discharge cycle count, or negative error code
 */
int32_t battery_get_cycle_count(void);

/**
 * @brief Enable temperature compensation
 * 
 * @param enable true to enable, false to disable
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_enable_temperature_compensation(bool enable);

/**
 * @brief Set temperature compensation coefficients
 * 
 * @param voltage_coeff Voltage temperature coefficient in mV/°C
 * @param capacity_coeff Capacity temperature coefficient in %/°C
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_set_temperature_coefficients(float voltage_coeff,
                                                     float capacity_coeff);

/**
 * @brief Get battery statistics
 * 
 * @param stats Pointer to store statistics
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_get_statistics(battery_statistics_t *stats);

/**
 * @brief Reset battery statistics
 * 
 * @return BATTERY_OK on success, error code on failure
 */
battery_error_t battery_reset_statistics(void);

/**
 * @brief Get battery capabilities
 * 
 * @return Bitmask of battery capabilities
 */
uint32_t battery_get_capabilities(void);

/**
 * @brief Battery alarm flags
 */
#define BATTERY_ALARM_LOW_VOLTAGE          (1 << 0)    /**< Low voltage alarm */
#define BATTERY_ALARM_HIGH_VOLTAGE         (1 << 1)    /**< High voltage alarm */
#define BATTERY_ALARM_OVER_CURRENT         (1 << 2)    /**< Over current alarm */
#define BATTERY_ALARM_UNDER_CURRENT        (1 << 3)    /**< Under current alarm */
#define BATTERY_ALARM_LOW_TEMPERATURE      (1 << 4)    /**< Low temperature alarm */
#define BATTERY_ALARM_HIGH_TEMPERATURE     (1 << 5)    /**< High temperature alarm */
#define BATTERY_ALARM_LOW_SOC              (1 << 6)    /**< Low state of charge alarm */
#define BATTERY_ALARM_CHARGING_FAULT       (1 << 7)    /**< Charging fault alarm */
#define BATTERY_ALARM_DISCHARGING_FAULT    (1 << 8)    /**< Discharging fault alarm */

/**
 * @brief Battery capability flags
 */
#define BATTERY_CAP_VOLTAGE_MONITOR        (1 << 0)    /**< Can monitor voltage */
#define BATTERY_CAP_CURRENT_MONITOR        (1 << 1)    /**< Can monitor current */
#define BATTERY_CAP_TEMPERATURE_MONITOR    (1 << 2)    /**< Can monitor temperature */
#define BATTERY_CAP_CHARGING_DETECTION     (1 << 3)    /**< Can detect charging */
#define BATTERY_CAP_FUEL_GAUGE             (1 << 4)    /**< Has fuel gauge */
#define BATTERY_CAP_CYCLE_COUNTING         (1 << 5)    /**< Can count cycles */
#define BATTERY_CAP_ALARMS                 (1 << 6)    /**< Supports alarms */
#define BATTERY_CAP_CALIBRATION            (1 << 7)    /**< Can be calibrated */
#define BATTERY_CAP_TEMP_COMPENSATION      (1 << 8)    /**< Temperature compensation */
#define BATTERY_CAP_LEARNING               (1 << 9)    /**< Can learn parameters */

/** @} */ // end of drv_battery group

#ifdef __cplusplus
}
#endif

#endif /* DRV_BATTERY_H */