/**
 * @file hal_gpio.h
 * @brief GPIO Hardware Abstraction Layer
 * 
 * This module provides a hardware-independent interface for GPIO operations.
 * The implementation is platform-specific, but the API remains consistent.
 */

#ifndef HAL_GPIO_H
#define HAL_GPIO_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal_gpio GPIO HAL
 * @{
 */

/**
 * @brief GPIO pin definitions
 * 
 * These are abstract pin numbers that map to physical pins
 * in the platform-specific implementation.
 */
typedef enum {
    GPIO_PIN_0 = 0,
    GPIO_PIN_1,
    GPIO_PIN_2,
    GPIO_PIN_3,
    GPIO_PIN_4,
    GPIO_PIN_5,
    GPIO_PIN_6,
    GPIO_PIN_7,
    GPIO_PIN_8,
    GPIO_PIN_9,
    GPIO_PIN_10,
    GPIO_PIN_11,
    GPIO_PIN_12,
    GPIO_PIN_13,
    GPIO_PIN_14,
    GPIO_PIN_15,
    GPIO_PIN_16,
    GPIO_PIN_17,
    GPIO_PIN_18,
    GPIO_PIN_19,
    GPIO_PIN_20,
    GPIO_PIN_21,
    GPIO_PIN_22,
    GPIO_PIN_23,
    GPIO_PIN_24,
    GPIO_PIN_25,
    GPIO_PIN_26,
    GPIO_PIN_27,
    GPIO_PIN_28,
    GPIO_PIN_29,
    GPIO_PIN_30,
    GPIO_PIN_31,
    
    // Special pins (if any)
    GPIO_PIN_LED = 100,      // Main LED (if exists)
    GPIO_PIN_BUTTON = 101,   // Main button (if exists)
    GPIO_PIN_DISP_RESET = 102, // Display reset pin
    GPIO_PIN_DISP_BUSY = 103,  // Display busy pin
    
    GPIO_PIN_MAX = 255
} gpio_pin_t;

/**
 * @brief GPIO mode configuration
 */
typedef enum {
    GPIO_MODE_INPUT = 0,          // Input mode
    GPIO_MODE_OUTPUT_PP,          // Output push-pull
    GPIO_MODE_OUTPUT_OD,          // Output open-drain
    GPIO_MODE_ALTERNATE_PP,       // Alternate function push-pull
    GPIO_MODE_ALTERNATE_OD,       // Alternate function open-drain
    GPIO_MODE_ANALOG,             // Analog mode
    GPIO_MODE_INTERRUPT_RISING,   // Interrupt on rising edge
    GPIO_MODE_INTERRUPT_FALLING,  // Interrupt on falling edge
    GPIO_MODE_INTERRUPT_BOTH      // Interrupt on both edges
} gpio_mode_t;

/**
 * @brief GPIO pull configuration
 */
typedef enum {
    GPIO_PULL_NONE = 0,   // No pull-up/pull-down
    GPIO_PULL_UP,         // Pull-up resistor
    GPIO_PULL_DOWN        // Pull-down resistor
} gpio_pull_t;

/**
 * @brief GPIO speed configuration
 */
typedef enum {
    GPIO_SPEED_LOW = 0,   // Low speed (2 MHz)
    GPIO_SPEED_MEDIUM,    // Medium speed (10 MHz)
    GPIO_SPEED_HIGH,      // High speed (50 MHz)
    GPIO_SPEED_VERY_HIGH  // Very high speed (100 MHz)
} gpio_speed_t;

/**
 * @brief GPIO pin state
 */
typedef enum {
    GPIO_PIN_RESET = 0,   // Pin is low (0)
    GPIO_PIN_SET = 1      // Pin is high (1)
} gpio_pin_state_t;

/**
 * @brief GPIO interrupt callback function type
 */
typedef void (*gpio_interrupt_callback_t)(gpio_pin_t pin, void *context);

/**
 * @brief GPIO configuration structure
 */
typedef struct {
    gpio_pin_t pin;           /**< GPIO pin number */
    gpio_mode_t mode;         /**< GPIO mode */
    gpio_pull_t pull;         /**< Pull-up/pull-down configuration */
    gpio_speed_t speed;       /**< GPIO speed */
    uint8_t alternate;        /**< Alternate function number (if applicable) */
} gpio_config_t;

/**
 * @brief GPIO interrupt configuration
 */
typedef struct {
    gpio_pin_t pin;                         /**< GPIO pin number */
    gpio_interrupt_callback_t callback;     /**< Interrupt callback function */
    void *context;                          /**< Callback context (passed to callback) */
    uint8_t priority;                       /**< Interrupt priority (lower = higher priority) */
} gpio_interrupt_config_t;

/**
 * @brief Initialize GPIO subsystem
 * 
 * This function must be called before using any GPIO functions.
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_init_system(void);

/**
 * @brief Deinitialize GPIO subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_deinit_system(void);

/**
 * @brief Initialize a specific GPIO pin
 * 
 * @param config Pointer to GPIO configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_init(const gpio_config_t *config);

/**
 * @brief Deinitialize a specific GPIO pin
 * 
 * @param pin GPIO pin to deinitialize
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_deinit(gpio_pin_t pin);

/**
 * @brief Write to a GPIO pin
 * 
 * @param pin GPIO pin to write to
 * @param state Pin state to set (GPIO_PIN_RESET or GPIO_PIN_SET)
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_write(gpio_pin_t pin, gpio_pin_state_t state);

/**
 * @brief Read from a GPIO pin
 * 
 * @param pin GPIO pin to read from
 * @return GPIO_PIN_RESET or GPIO_PIN_SET, or negative error code
 */
gpio_pin_state_t hal_gpio_read(gpio_pin_t pin);

/**
 * @brief Toggle a GPIO pin
 * 
 * If the pin is high, it becomes low, and vice versa.
 * 
 * @param pin GPIO pin to toggle
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_toggle(gpio_pin_t pin);

/**
 * @brief Configure GPIO interrupt
 * 
 * @param config Pointer to interrupt configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_configure_interrupt(const gpio_interrupt_config_t *config);

/**
 * @brief Enable GPIO interrupt
 * 
 * @param pin GPIO pin to enable interrupt for
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_enable_interrupt(gpio_pin_t pin);

/**
 * @brief Disable GPIO interrupt
 * 
 * @param pin GPIO pin to disable interrupt for
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_disable_interrupt(gpio_pin_t pin);

/**
 * @brief Clear pending interrupt for a GPIO pin
 * 
 * @param pin GPIO pin to clear interrupt for
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_clear_interrupt(gpio_pin_t pin);

/**
 * @brief Get GPIO interrupt status
 * 
 * @param pin GPIO pin to check
 * @return true if interrupt is pending, false otherwise
 */
bool hal_gpio_get_interrupt_status(gpio_pin_t pin);

/**
 * @brief Lock GPIO configuration
 * 
 * Prevents further modification of GPIO configuration until reset.
 * 
 * @param pin GPIO pin to lock
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_lock(gpio_pin_t pin);

/**
 * @brief Get GPIO pin capabilities
 * 
 * Returns a bitmask of supported capabilities for a pin.
 * 
 * @param pin GPIO pin to check
 * @return Bitmask of capabilities (see GPIO_CAP_* macros)
 */
uint32_t hal_gpio_get_capabilities(gpio_pin_t pin);

/**
 * @brief Set GPIO pin alternate function
 * 
 * @param pin GPIO pin to configure
 * @param alternate Alternate function number
 * @return 0 on success, negative error code on failure
 */
int hal_gpio_set_alternate(gpio_pin_t pin, uint8_t alternate);

/**
 * @brief GPIO capability flags
 */
#define GPIO_CAP_INPUT          (1 << 0)    /**< Can be configured as input */
#define GPIO_CAP_OUTPUT_PP      (1 << 1)    /**< Can be configured as output push-pull */
#define GPIO_CAP_OUTPUT_OD      (1 << 2)    /**< Can be configured as output open-drain */
#define GPIO_CAP_ALTERNATE      (1 << 3)    /**< Supports alternate functions */
#define GPIO_CAP_ANALOG         (1 << 4)    /**< Can be configured as analog */
#define GPIO_CAP_INTERRUPT      (1 << 5)    /**< Supports interrupts */
#define GPIO_CAP_PULL_UP        (1 << 6)    /**< Supports pull-up resistor */
#define GPIO_CAP_PULL_DOWN      (1 << 7)    /**< Supports pull-down resistor */
#define GPIO_CAP_SPEED_LOW      (1 << 8)    /**< Supports low speed */
#define GPIO_CAP_SPEED_MEDIUM   (1 << 9)    /**< Supports medium speed */
#define GPIO_CAP_SPEED_HIGH     (1 << 10)   /**< Supports high speed */
#define GPIO_CAP_SPEED_VERY_HIGH (1 << 11)  /**< Supports very high speed */

/**
 * @brief GPIO error codes
 */
typedef enum {
    GPIO_OK = 0,                    /**< Operation successful */
    GPIO_ERROR_INVALID_PIN = -1,    /**< Invalid pin number */
    GPIO_ERROR_INVALID_MODE = -2,   /**< Invalid mode for pin */
    GPIO_ERROR_INVALID_CONFIG = -3, /**< Invalid configuration */
    GPIO_ERROR_NOT_INITIALIZED = -4,/**< GPIO not initialized */
    GPIO_ERROR_ALREADY_INIT = -5,   /**< GPIO already initialized */
    GPIO_ERROR_INTERRUPT = -6,      /**< Interrupt error */
    GPIO_ERROR_HARDWARE = -7,       /**< Hardware error */
    GPIO_ERROR_TIMEOUT = -8,        /**< Operation timeout */
    GPIO_ERROR_BUSY = -9,           /**< Resource busy */
    GPIO_ERROR_NO_MEMORY = -10,     /**< Memory allocation failed */
} gpio_error_t;

/** @} */ // end of hal_gpio group

#ifdef __cplusplus
}
#endif

#endif /* HAL_GPIO_H */