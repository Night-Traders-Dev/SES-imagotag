/**
 * @file error.h
 * @brief Error handling utilities
 * 
 * This module provides common error handling utilities for the SDK.
 */

#ifndef ERROR_H
#define ERROR_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup utilities_error Error Handling
 * @{
 */

/**
 * @brief Error severity levels
 */
typedef enum {
    ERROR_SEVERITY_DEBUG = 0,   /**< Debug information */
    ERROR_SEVERITY_INFO,        /**< Informational message */
    ERROR_SEVERITY_WARNING,     /**< Warning - non-critical issue */
    ERROR_SEVERITY_ERROR,       /**< Error - recoverable issue */
    ERROR_SEVERITY_CRITICAL,    /**< Critical error - may cause system failure */
    ERROR_SEVERITY_FATAL        /**< Fatal error - system cannot continue */
} error_severity_t;

/**
 * @brief Error domain (module where error originated)
 */
typedef enum {
    ERROR_DOMAIN_SYSTEM = 0,    /**< System errors */
    ERROR_DOMAIN_HAL,           /**< Hardware Abstraction Layer errors */
    ERROR_DOMAIN_DISPLAY,       /**< Display driver errors */
    ERROR_DOMAIN_BLE,           /**< BLE driver errors */
    ERROR_DOMAIN_FLASH,         /**< Flash driver errors */
    ERROR_DOMAIN_BATTERY,       /**< Battery monitor errors */
    ERROR_DOMAIN_MEMORY,        /**< Memory management errors */
    ERROR_DOMAIN_NETWORK,       /**< Network errors */
    ERROR_DOMAIN_SECURITY,      /**< Security errors */
    ERROR_DOMAIN_APPLICATION    /**< Application errors */
} error_domain_t;

/**
 * @brief Error information structure
 */
typedef struct {
    uint32_t code;              /**< Error code */
    error_severity_t severity;  /**< Error severity */
    error_domain_t domain;      /**< Error domain */
    const char *message;        /**< Error message */
    const char *file;           /**< Source file where error occurred */
    uint32_t line;              /**< Line number where error occurred */
    uint32_t timestamp;         /**< Timestamp when error occurred */
    void *context;              /**< Additional error context */
} error_info_t;

/**
 * @brief Error callback function type
 */
typedef void (*error_callback_t)(const error_info_t *error, void *user_context);

/**
 * @brief Initialize error handling system
 * 
 * @return true on success, false on failure
 */
bool error_init(void);

/**
 * @brief Deinitialize error handling system
 */
void error_deinit(void);

/**
 * @brief Register error callback
 * 
 * @param callback Callback function
 * @param user_context User context for callback
 * @return true on success, false on failure
 */
bool error_register_callback(error_callback_t callback, void *user_context);

/**
 * @brief Unregister error callback
 * 
 * @param callback Callback function to unregister
 * @return true on success, false on failure
 */
bool error_unregister_callback(error_callback_t callback);

/**
 * @brief Report an error
 * 
 * @param code Error code
 * @param severity Error severity
 * @param domain Error domain
 * @param message Error message
 * @param file Source file
 * @param line Line number
 * @param context Additional context (can be NULL)
 */
void error_report(uint32_t code, error_severity_t severity,
                  error_domain_t domain, const char *message,
                  const char *file, uint32_t line, void *context);

/**
 * @brief Clear error history
 */
void error_clear_history(void);

/**
 * @brief Get last error
 * 
 * @param error Pointer to store error information
 * @return true if error was retrieved, false if no errors
 */
bool error_get_last(error_info_t *error);

/**
 * @brief Get error count
 * 
 * @param severity Minimum severity to count
 * @return Number of errors with given or higher severity
 */
uint32_t error_get_count(error_severity_t severity);

/**
 * @brief Check if errors have occurred
 * 
 * @param severity Minimum severity to check
 * @return true if errors exist, false otherwise
 */
bool error_has_occurred(error_severity_t severity);

/**
 * @brief Get error statistics
 * 
 * @param counts Array to store error counts by severity
 * @param size Size of array (must be at least ERROR_SEVERITY_FATAL + 1)
 */
void error_get_statistics(uint32_t *counts, size_t size);

/**
 * @brief Convert error code to string
 * 
 * @param code Error code
 * @param domain Error domain
 * @return Error code description, or NULL if unknown
 */
const char *error_code_to_string(uint32_t code, error_domain_t domain);

/**
 * @brief Convert error severity to string
 * 
 * @param severity Error severity
 * @return Severity string
 */
const char *error_severity_to_string(error_severity_t severity);

/**
 * @brief Convert error domain to string
 * 
 * @param domain Error domain
 * @return Domain string
 */
const char *error_domain_to_string(error_domain_t domain);

/**
 * @brief Set error reporting threshold
 * 
 * Errors below this threshold will not be reported.
 * 
 * @param threshold Minimum severity to report
 */
void error_set_reporting_threshold(error_severity_t threshold);

/**
 * @brief Get error reporting threshold
 * 
 * @return Current reporting threshold
 */
error_severity_t error_get_reporting_threshold(void);

/**
 * @brief Enable/disable error logging
 * 
 * @param enable true to enable, false to disable
 */
void error_set_logging_enabled(bool enable);

/**
 * @brief Check if error logging is enabled
 * 
 * @return true if enabled, false otherwise
 */
bool error_is_logging_enabled(void);

/**
 * @brief Set maximum error history size
 * 
 * @param size Maximum number of errors to keep in history
 */
void error_set_history_size(uint32_t size);

/**
 * @brief Get maximum error history size
 * 
 * @return Current history size
 */
uint32_t error_get_history_size(void);

/**
 * @brief Dump error history to debug output
 */
void error_dump_history(void);

/**
 * @brief Error reporting macros
 */

/**
 * @brief Report a debug message
 */
#define ERROR_DEBUG(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_DEBUG, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Report an informational message
 */
#define ERROR_INFO(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_INFO, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Report a warning
 */
#define ERROR_WARNING(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_WARNING, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Report an error
 */
#define ERROR_ERROR(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_ERROR, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Report a critical error
 */
#define ERROR_CRITICAL(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_CRITICAL, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Report a fatal error
 */
#define ERROR_FATAL(domain, code, message, ...) \
    error_report(code, ERROR_SEVERITY_FATAL, domain, message, __FILE__, __LINE__, NULL)

/**
 * @brief Check and handle error
 */
#define ERROR_CHECK(condition, domain, code, message, ...) \
    do { \
        if (!(condition)) { \
            error_report(code, ERROR_SEVERITY_ERROR, domain, message, __FILE__, __LINE__, NULL); \
        } \
    } while (0)

/**
 * @brief Return error if condition fails
 */
#define ERROR_RETURN_IF(condition, domain, code, message, ...) \
    do { \
        if ((condition)) { \
            error_report(code, ERROR_SEVERITY_ERROR, domain, message, __FILE__, __LINE__, NULL); \
            return code; \
        } \
    } while (0)

/**
 * @brief Return error if condition fails with specific return value
 */
#define ERROR_RETURN_VALUE_IF(condition, return_value, domain, code, message, ...) \
    do { \
        if ((condition)) { \
            error_report(code, ERROR_SEVERITY_ERROR, domain, message, __FILE__, __LINE__, NULL); \
            return return_value; \
        } \
    } while (0)

/**
 * @brief Common error codes
 */

/** System error codes */
#define ERROR_SYSTEM_OK                  0x00000000  /**< No error */
#define ERROR_SYSTEM_INIT_FAILED         0x00000001  /**< System initialization failed */
#define ERROR_SYSTEM_NOT_INITIALIZED     0x00000002  /**< System not initialized */
#define ERROR_SYSTEM_MEMORY              0x00000003  /**< Memory allocation failed */
#define ERROR_SYSTEM_TIMEOUT             0x00000004  /**< Operation timeout */
#define ERROR_SYSTEM_BUSY                0x00000005  /**< Resource busy */
#define ERROR_SYSTEM_INVALID_PARAM       0x00000006  /**< Invalid parameter */
#define ERROR_SYSTEM_UNSUPPORTED         0x00000007  /**< Unsupported operation */
#define ERROR_SYSTEM_HARDWARE            0x00000008  /**< Hardware error */
#define ERROR_SYSTEM_SOFTWARE            0x00000009  /**< Software error */
#define ERROR_SYSTEM_COMMUNICATION       0x0000000A  /**< Communication error */
#define ERROR_SYSTEM_SECURITY            0x0000000B  /**< Security error */
#define ERROR_SYSTEM_POWER               0x0000000C  /**< Power error */
#define ERROR_SYSTEM_TEMPERATURE         0x0000000D  /**< Temperature error */
#define ERROR_SYSTEM_CALIBRATION         0x0000000E  /**< Calibration error */

/** @} */ // end of utilities_error group

#ifdef __cplusplus
}
#endif

#endif /* ERROR_H */