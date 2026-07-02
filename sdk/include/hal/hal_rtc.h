/**
 * @file hal_rtc.h
 * @brief RTC (Real-Time Clock) Hardware Abstraction Layer
 * 
 * This module provides a hardware-independent interface for RTC operations.
 */

#ifndef HAL_RTC_H
#define HAL_RTC_H

#include <stdint.h>
#include <stdbool.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal_rtc RTC HAL
 * @{
 */

/**
 * @brief RTC time structure
 */
typedef struct {
    uint8_t hours;      /**< Hours (0-23) */
    uint8_t minutes;    /**< Minutes (0-59) */
    uint8_t seconds;    /**< Seconds (0-59) */
    uint8_t subseconds; /**< Subseconds (resolution depends on hardware) */
} rtc_time_t;

/**
 * @brief RTC date structure
 */
typedef struct {
    uint8_t day;        /**< Day of month (1-31) */
    uint8_t month;      /**< Month (1-12) */
    uint16_t year;      /**< Year (e.g., 2026) */
    uint8_t weekday;    /**< Day of week (0=Sunday, 6=Saturday) */
} rtc_date_t;

/**
 * @brief RTC alarm configuration
 */
typedef struct {
    uint8_t alarm_mask;         /**< Alarm mask (see RTC_ALARM_MASK_* macros) */
    rtc_time_t time;            /**< Alarm time */
    rtc_date_t date;            /**< Alarm date (if date alarm enabled) */
    bool weekday_alarm;         /**< True for weekday alarm, false for date alarm */
} rtc_alarm_config_t;

/**
 * @brief RTC wakeup timer configuration
 */
typedef struct {
    uint32_t period;            /**< Wakeup period (units depend on clock source) */
    uint8_t clock_source;       /**< Clock source (see RTC_WAKEUP_CLOCK_* macros) */
} rtc_wakeup_config_t;

/**
 * @brief RTC calibration configuration
 */
typedef struct {
    int8_t ppm;                 /**< Calibration in parts per million (-511 to +512) */
    bool smooth_calibration;    /**< Enable smooth calibration if supported */
} rtc_calibration_config_t;

/**
 * @brief RTC callback function types
 */
typedef void (*rtc_alarm_callback_t)(uint8_t alarm_id, void *context);
typedef void (*rtc_wakeup_callback_t)(void *context);
typedef void (*rtc_tamper_callback_t)(uint8_t tamper_id, void *context);

/**
 * @brief Initialize RTC subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_init_system(void);

/**
 * @brief Deinitialize RTC subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_deinit_system(void);

/**
 * @brief Initialize RTC
 * 
 * @param clock_source RTC clock source (implementation specific)
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_init(uint32_t clock_source);

/**
 * @brief Deinitialize RTC
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_deinit(void);

/**
 * @brief Start RTC
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_start(void);

/**
 * @brief Stop RTC
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_stop(void);

/**
 * @brief Get RTC time
 * 
 * @param time Pointer to store current time
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_get_time(rtc_time_t *time);

/**
 * @brief Set RTC time
 * 
 * @param time Pointer to time to set
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_set_time(const rtc_time_t *time);

/**
 * @brief Get RTC date
 * 
 * @param date Pointer to store current date
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_get_date(rtc_date_t *date);

/**
 * @brief Set RTC date
 * 
 * @param date Pointer to date to set
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_set_date(const rtc_date_t *date);

/**
 * @brief Get RTC timestamp (Unix time)
 * 
 * @return Unix timestamp (seconds since 1970-01-01 00:00:00 UTC)
 */
time_t hal_rtc_get_timestamp(void);

/**
 * @brief Set RTC timestamp (Unix time)
 * 
 * @param timestamp Unix timestamp to set
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_set_timestamp(time_t timestamp);

/**
 * @brief Configure RTC alarm
 * 
 * @param alarm_id Alarm identifier (0 for alarm A, 1 for alarm B, etc.)
 * @param config Pointer to alarm configuration
 * @param callback Callback function for alarm interrupt (can be NULL)
 * @param context Callback context
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_configure_alarm(uint8_t alarm_id,
                            const rtc_alarm_config_t *config,
                            rtc_alarm_callback_t callback,
                            void *context);

/**
 * @brief Enable RTC alarm
 * 
 * @param alarm_id Alarm identifier
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_enable_alarm(uint8_t alarm_id);

/**
 * @brief Disable RTC alarm
 * 
 * @param alarm_id Alarm identifier
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_disable_alarm(uint8_t alarm_id);

/**
 * @brief Clear RTC alarm flag
 * 
 * @param alarm_id Alarm identifier
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_clear_alarm_flag(uint8_t alarm_id);

/**
 * @brief Configure RTC wakeup timer
 * 
 * @param config Pointer to wakeup configuration
 * @param callback Callback function for wakeup interrupt (can be NULL)
 * @param context Callback context
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_configure_wakeup(const rtc_wakeup_config_t *config,
                             rtc_wakeup_callback_t callback,
                             void *context);

/**
 * @brief Enable RTC wakeup timer
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_enable_wakeup(void);

/**
 * @brief Disable RTC wakeup timer
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_disable_wakeup(void);

/**
 * @brief Clear RTC wakeup flag
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_clear_wakeup_flag(void);

/**
 * @brief Configure RTC calibration
 * 
 * @param config Pointer to calibration configuration
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_configure_calibration(const rtc_calibration_config_t *config);

/**
 * @brief Get RTC calibration
 * 
 * @param config Pointer to store calibration configuration
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_get_calibration(rtc_calibration_config_t *config);

/**
 * @brief Synchronize RTC with external reference
 * 
 * @param reference_timestamp Reference timestamp
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_synchronize(time_t reference_timestamp);

/**
 * @brief Get RTC accuracy estimate
 * 
 * @return Estimated accuracy in parts per million (ppm)
 */
int32_t hal_rtc_get_accuracy_ppm(void);

/**
 * @brief Check if RTC has lost power
 * 
 * @return true if RTC lost power and needs reinitialization
 */
bool hal_rtc_has_lost_power(void);

/**
 * @brief Clear RTC power loss flag
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_clear_power_loss_flag(void);

/**
 * @brief Enable RTC backup domain write protection
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_enable_backup_write_protection(void);

/**
 * @brief Disable RTC backup domain write protection
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_disable_backup_write_protection(void);

/**
 * @brief Read from RTC backup register
 * 
 * @param register_index Backup register index (0-31 typically)
 * @param value Pointer to store read value
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_read_backup_register(uint8_t register_index, uint32_t *value);

/**
 * @brief Write to RTC backup register
 * 
 * @param register_index Backup register index (0-31 typically)
 * @param value Value to write
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_write_backup_register(uint8_t register_index, uint32_t value);

/**
 * @brief Get RTC temperature compensation value
 * 
 * @param temperature_c Temperature in degrees Celsius
 * @return Compensation value (implementation specific)
 */
int32_t hal_rtc_get_temperature_compensation(int8_t temperature_c);

/**
 * @brief Apply temperature compensation
 * 
 * @param temperature_c Current temperature in degrees Celsius
 * @return 0 on success, negative error code on failure
 */
int hal_rtc_apply_temperature_compensation(int8_t temperature_c);

/**
 * @brief RTC alarm mask bits
 */
#define RTC_ALARM_MASK_SECONDS     (1 << 0)    /**< Don't match seconds */
#define RTC_ALARM_MASK_MINUTES     (1 << 1)    /**< Don't match minutes */
#define RTC_ALARM_MASK_HOURS       (1 << 2)    /**< Don't match hours */
#define RTC_ALARM_MASK_DAY_DATE    (1 << 3)    /**< Don't match day/date */
#define RTC_ALARM_MASK_MONTH       (1 << 4)    /**< Don't match month */
#define RTC_ALARM_MASK_WEEKDAY     (1 << 5)    /**< Don't match weekday */

/**
 * @brief RTC wakeup clock sources
 */
#define RTC_WAKEUP_CLOCK_RTCCLK_DIV16    0     /**< RTC clock divided by 16 */
#define RTC_WAKEUP_CLOCK_RTCCLK_DIV8     1     /**< RTC clock divided by 8 */
#define RTC_WAKEUP_CLOCK_RTCCLK_DIV4     2     /**< RTC clock divided by 4 */
#define RTC_WAKEUP_CLOCK_RTCCLK_DIV2     3     /**< RTC clock divided by 2 */
#define RTC_WAKEUP_CLOCK_CK_SPRE         4     /**< Clocked by ck_spre (usually 1Hz) */
#define RTC_WAKEUP_CLOCK_CK_SPRE_2       5     /**< Clocked by ck_spre with offset */

/**
 * @brief RTC error codes
 */
typedef enum {
    RTC_OK = 0,                         /**< Operation successful */
    RTC_ERROR_NOT_INITIALIZED = -1,     /**< RTC not initialized */
    RTC_ERROR_INVALID_TIME = -2,        /**< Invalid time value */
    RTC_ERROR_INVALID_DATE = -3,        /**< Invalid date value */
    RTC_ERROR_INVALID_ALARM = -4,       /**< Invalid alarm configuration */
    RTC_ERROR_ALARM_ACTIVE = -5,        /**< Alarm already active */
    RTC_ERROR_WAKEUP_ACTIVE = -6,       /**< Wakeup timer already active */
    RTC_ERROR_CALIBRATION = -7,         /**< Calibration error */
    RTC_ERROR_BACKUP_DOMAIN = -8,       /**< Backup domain error */
    RTC_ERROR_HARDWARE = -9,            /**< Hardware error */
    RTC_ERROR_TIMEOUT = -10,            /**< Operation timeout */
    RTC_ERROR_NO_MEMORY = -11,          /**< Memory allocation failed */
    RTC_ERROR_INVALID_PARAM = -12       /**< Invalid parameter */
} rtc_error_t;

/** @} */ // end of hal_rtc group

#ifdef __cplusplus
}
#endif

#endif /* HAL_RTC_H */