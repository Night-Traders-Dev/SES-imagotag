/**
 * @file hal_timer.h
 * @brief Timer Hardware Abstraction Layer
 * 
 * This module provides a hardware-independent interface for timer operations.
 */

#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @defgroup hal_timer Timer HAL
 * @{
 */

/**
 * @brief Timer instance identifiers
 */
typedef enum {
    TIMER_INSTANCE_0 = 0,  /**< Timer instance 0 */
    TIMER_INSTANCE_1,      /**< Timer instance 1 */
    TIMER_INSTANCE_2,      /**< Timer instance 2 */
    TIMER_INSTANCE_3,      /**< Timer instance 3 */
    TIMER_INSTANCE_4,      /**< Timer instance 4 */
    TIMER_INSTANCE_5,      /**< Timer instance 5 */
    TIMER_INSTANCE_6,      /**< Timer instance 6 */
    TIMER_INSTANCE_7,      /**< Timer instance 7 */
    TIMER_INSTANCE_MAX
} timer_instance_t;

/**
 * @brief Timer mode configuration
 */
typedef enum {
    TIMER_MODE_COUNTER = 0,    /**< Simple counter mode */
    TIMER_MODE_PWM,            /**< PWM generation mode */
    TIMER_MODE_CAPTURE,        /**< Input capture mode */
    TIMER_MODE_COMPARE,        /**< Output compare mode */
    TIMER_MODE_ENCODER,        /**< Encoder interface mode */
    TIMER_MODE_ONE_SHOT,       /**< One-shot mode */
    TIMER_MODE_PERIODIC        /**< Periodic mode */
} timer_mode_t;

/**
 * @brief Timer channel identifiers
 */
typedef enum {
    TIMER_CHANNEL_0 = 0,   /**< Timer channel 0 */
    TIMER_CHANNEL_1,       /**< Timer channel 1 */
    TIMER_CHANNEL_2,       /**< Timer channel 2 */
    TIMER_CHANNEL_3,       /**< Timer channel 3 */
    TIMER_CHANNEL_MAX
} timer_channel_t;

/**
 * @brief Timer output compare mode
 */
typedef enum {
    TIMER_OC_MODE_FROZEN = 0,          /**< Frozen */
    TIMER_OC_MODE_ACTIVE,              /**< Set channel to active level on match */
    TIMER_OC_MODE_INACTIVE,            /**< Set channel to inactive level on match */
    TIMER_OC_MODE_TOGGLE,              /**< Toggle channel on match */
    TIMER_OC_MODE_FORCED_ACTIVE,       /**< Force channel to active level */
    TIMER_OC_MODE_FORCED_INACTIVE,     /**< Force channel to inactive level */
    TIMER_OC_MODE_PWM1,                /**< PWM mode 1 */
    TIMER_OC_MODE_PWM2                 /**< PWM mode 2 */
} timer_oc_mode_t;

/**
 * @brief Timer input capture mode
 */
typedef enum {
    TIMER_IC_MODE_RISING = 0,          /**< Capture on rising edge */
    TIMER_IC_MODE_FALLING,             /**< Capture on falling edge */
    TIMER_IC_MODE_BOTH,                /**< Capture on both edges */
    TIMER_IC_MODE_RESET                /**< Reset on capture */
} timer_ic_mode_t;

/**
 * @brief Timer interrupt sources
 */
typedef enum {
    TIMER_INTERRUPT_UPDATE = (1 << 0),     /**< Update interrupt */
    TIMER_INTERRUPT_CC0 = (1 << 1),        /**< Capture/Compare 0 interrupt */
    TIMER_INTERRUPT_CC1 = (1 << 2),        /**< Capture/Compare 1 interrupt */
    TIMER_INTERRUPT_CC2 = (1 << 3),        /**< Capture/Compare 2 interrupt */
    TIMER_INTERRUPT_CC3 = (1 << 4),        /**< Capture/Compare 3 interrupt */
    TIMER_INTERRUPT_TRIGGER = (1 << 5),    /**< Trigger interrupt */
    TIMER_INTERRUPT_BREAK = (1 << 6),      /**< Break interrupt */
    TIMER_INTERRUPT_ALL = 0x7F             /**< All interrupts */
} timer_interrupt_t;

/**
 * @brief Timer callback function type
 */
typedef void (*timer_callback_t)(timer_instance_t instance, 
                                 timer_interrupt_t interrupt_source,
                                 void *context);

/**
 * @brief Timer configuration structure
 */
typedef struct {
    timer_instance_t instance;     /**< Timer instance */
    timer_mode_t mode;             /**< Timer mode */
    uint32_t prescaler;            /**< Prescaler value */
    uint32_t period;               /**< Period value (auto-reload value) */
    bool auto_reload;              /**< Auto-reload enabled */
    uint32_t clock_frequency_hz;   /**< Timer clock frequency in Hz */
} timer_config_t;

/**
 * @brief Timer channel configuration
 */
typedef struct {
    timer_channel_t channel;       /**< Timer channel */
    timer_oc_mode_t oc_mode;       /**< Output compare mode */
    timer_ic_mode_t ic_mode;       /**< Input capture mode */
    uint32_t compare_value;        /**< Compare value for output compare */
    uint32_t pulse_width;          /**< Pulse width for PWM (in ticks) */
    bool output_enable;            /**< Output enable */
    bool output_invert;            /**< Output inversion */
    bool output_idle_state;        /**< Output idle state */
} timer_channel_config_t;

/**
 * @brief Timer interrupt configuration
 */
typedef struct {
    timer_interrupt_t interrupts;  /**< Interrupts to enable */
    timer_callback_t callback;     /**< Callback function */
    void *context;                 /**< Callback context */
    uint8_t priority;              /**< Interrupt priority */
} timer_interrupt_config_t;

/**
 * @brief Timer status flags
 */
typedef enum {
    TIMER_STATUS_UPDATE = (1 << 0),    /**< Update flag */
    TIMER_STATUS_CC0 = (1 << 1),       /**< Capture/Compare 0 flag */
    TIMER_STATUS_CC1 = (1 << 2),       /**< Capture/Compare 1 flag */
    TIMER_STATUS_CC2 = (1 << 3),       /**< Capture/Compare 2 flag */
    TIMER_STATUS_CC3 = (1 << 4),       /**< Capture/Compare 3 flag */
    TIMER_STATUS_TRIGGER = (1 << 5),   /**< Trigger flag */
    TIMER_STATUS_BREAK = (1 << 6),     /**< Break flag */
    TIMER_STATUS_OVERFLOW = (1 << 7)   /**< Counter overflow flag */
} timer_status_t;

/**
 * @brief Initialize timer subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_timer_init_system(void);

/**
 * @brief Deinitialize timer subsystem
 * 
 * @return 0 on success, negative error code on failure
 */
int hal_timer_deinit_system(void);

/**
 * @brief Initialize a specific timer instance
 * 
 * @param config Pointer to timer configuration structure
 * @return 0 on success, negative error code on failure
 */
int hal_timer_init(const timer_config_t *config);

/**
 * @brief Deinitialize a specific timer instance
 * 
 * @param instance Timer instance to deinitialize
 * @return 0 on success, negative error code on failure
 */
int hal_timer_deinit(timer_instance_t instance);

/**
 * @brief Configure timer channel
 * 
 * @param instance Timer instance
 * @param channel_config Pointer to channel configuration
 * @return 0 on success, negative error code on failure
 */
int hal_timer_configure_channel(timer_instance_t instance,
                                const timer_channel_config_t *channel_config);

/**
 * @brief Configure timer interrupts
 * 
 * @param instance Timer instance
 * @param interrupt_config Pointer to interrupt configuration
 * @return 0 on success, negative error code on failure
 */
int hal_timer_configure_interrupt(timer_instance_t instance,
                                  const timer_interrupt_config_t *interrupt_config);

/**
 * @brief Start timer
 * 
 * @param instance Timer instance
 * @return 0 on success, negative error code on failure
 */
int hal_timer_start(timer_instance_t instance);

/**
 * @brief Stop timer
 * 
 * @param instance Timer instance
 * @return 0 on success, negative error code on failure
 */
int hal_timer_stop(timer_instance_t instance);

/**
 * @brief Reset timer
 * 
 * Resets the timer counter to 0.
 * 
 * @param instance Timer instance
 * @return 0 on success, negative error code on failure
 */
int hal_timer_reset(timer_instance_t instance);

/**
 * @brief Get timer counter value
 * 
 * @param instance Timer instance
 * @return Current counter value
 */
uint32_t hal_timer_get_counter(timer_instance_t instance);

/**
 * @brief Set timer counter value
 * 
 * @param instance Timer instance
 * @param value New counter value
 * @return 0 on success, negative error code on failure
 */
int hal_timer_set_counter(timer_instance_t instance, uint32_t value);

/**
 * @brief Get timer capture value
 * 
 * @param instance Timer instance
 * @param channel Timer channel
 * @return Capture value
 */
uint32_t hal_timer_get_capture(timer_instance_t instance, timer_channel_t channel);

/**
 * @brief Set timer compare value
 * 
 * @param instance Timer instance
 * @param channel Timer channel
 * @param value Compare value
 * @return 0 on success, negative error code on failure
 */
int hal_timer_set_compare(timer_instance_t instance, timer_channel_t channel, uint32_t value);

/**
 * @brief Get timer status flags
 * 
 * @param instance Timer instance
 * @return Bitmask of status flags
 */
uint32_t hal_timer_get_status(timer_instance_t instance);

/**
 * @brief Clear timer status flags
 * 
 * @param instance Timer instance
 * @param flags Flags to clear
 * @return 0 on success, negative error code on failure
 */
int hal_timer_clear_status(timer_instance_t instance, uint32_t flags);

/**
 * @brief Enable timer interrupt
 * 
 * @param instance Timer instance
 * @param interrupt Interrupt to enable
 * @return 0 on success, negative error code on failure
 */
int hal_timer_enable_interrupt(timer_instance_t instance, timer_interrupt_t interrupt);

/**
 * @brief Disable timer interrupt
 * 
 * @param instance Timer instance
 * @param interrupt Interrupt to disable
 * @return 0 on success, negative error code on failure
 */
int hal_timer_disable_interrupt(timer_instance_t instance, timer_interrupt_t interrupt);

/**
 * @brief Generate timer software event
 * 
 * @param instance Timer instance
 * @param event Event to generate (TIMER_INTERRUPT_*)
 * @return 0 on success, negative error code on failure
 */
int hal_timer_generate_event(timer_instance_t instance, timer_interrupt_t event);

/**
 * @brief Set timer prescaler
 * 
 * @param instance Timer instance
 * @param prescaler New prescaler value
 * @return 0 on success, negative error code on failure
 */
int hal_timer_set_prescaler(timer_instance_t instance, uint32_t prescaler);

/**
 * @brief Set timer period
 * 
 * @param instance Timer instance
 * @param period New period value
 * @return 0 on success, negative error code on failure
 */
int hal_timer_set_period(timer_instance_t instance, uint32_t period);

/**
 * @brief Get timer frequency
 * 
 * @param instance Timer instance
 * @return Timer frequency in Hz
 */
uint32_t hal_timer_get_frequency(timer_instance_t instance);

/**
 * @brief Set timer frequency
 * 
 * @param instance Timer instance
 * @param frequency_hz Desired frequency in Hz
 * @return Actual frequency set, or negative error code
 */
int hal_timer_set_frequency(timer_instance_t instance, uint32_t frequency_hz);

/**
 * @brief Configure timer for PWM output
 * 
 * @param instance Timer instance
 * @param channel Timer channel
 * @param frequency_hz PWM frequency in Hz
 * @param duty_cycle Duty cycle (0.0 to 1.0)
 * @return 0 on success, negative error code on failure
 */
int hal_timer_configure_pwm(timer_instance_t instance,
                            timer_channel_t channel,
                            uint32_t frequency_hz,
                            float duty_cycle);

/**
 * @brief Set PWM duty cycle
 * 
 * @param instance Timer instance
 * @param channel Timer channel
 * @param duty_cycle Duty cycle (0.0 to 1.0)
 * @return 0 on success, negative error code on failure
 */
int hal_timer_set_pwm_duty_cycle(timer_instance_t instance,
                                 timer_channel_t channel,
                                 float duty_cycle);

/**
 * @brief Configure timer for input capture
 * 
 * @param instance Timer instance
 * @param channel Timer channel
 * @return 0 on success, negative error code on failure
 */
int hal_timer_configure_input_capture(timer_instance_t instance, timer_channel_t channel);

/**
 * @brief Get timer elapsed time
 * 
 * @param instance Timer instance
 * @return Elapsed time in microseconds
 */
uint64_t hal_timer_get_elapsed_time_us(timer_instance_t instance);

/**
 * @brief Delay using timer (blocking)
 * 
 * @param instance Timer instance
 * @param delay_us Delay in microseconds
 * @return 0 on success, negative error code on failure
 */
int hal_timer_delay_us(timer_instance_t instance, uint32_t delay_us);

/**
 * @brief Delay using timer (blocking)
 * 
 * @param instance Timer instance
 * @param delay_ms Delay in milliseconds
 * @return 0 on success, negative error code on failure
 */
int hal_timer_delay_ms(timer_instance_t instance, uint32_t delay_ms);

/**
 * @brief Get timer capabilities
 * 
 * @param instance Timer instance
 * @return Bitmask of timer capabilities
 */
uint32_t hal_timer_get_capabilities(timer_instance_t instance);

/**
 * @brief Timer capability flags
 */
#define TIMER_CAP_COUNTER     (1 << 0)    /**< Can operate as counter */
#define TIMER_CAP_PWM         (1 << 1)    /**< Can generate PWM */
#define TIMER_CAP_CAPTURE     (1 << 2)    /**< Can capture input */
#define TIMER_CAP_COMPARE     (1 << 3)    /**< Can compare output */
#define TIMER_CAP_ENCODER     (1 << 4)    /**< Can interface with encoder */
#define TIMER_CAP_DMA         (1 << 5)    /**< Supports DMA */
#define TIMER_CAP_INTERRUPT   (1 << 6)    /**< Supports interrupts */
#define TIMER_CAP_32BIT       (1 << 7)    /**< 32-bit counter */
#define TIMER_CAP_16BIT       (1 << 8)    /**< 16-bit counter */

/**
 * @brief Timer error codes
 */
typedef enum {
    TIMER_OK = 0,                       /**< Operation successful */
    TIMER_ERROR_INVALID_INSTANCE = -1,  /**< Invalid timer instance */
    TIMER_ERROR_INVALID_CONFIG = -2,    /**< Invalid configuration */
    TIMER_ERROR_NOT_INITIALIZED = -3,   /**< Timer not initialized */
    TIMER_ERROR_INVALID_CHANNEL = -4,   /**< Invalid timer channel */
    TIMER_ERROR_INVALID_MODE = -5,      /**< Invalid mode for timer */
    TIMER_ERROR_BUSY = -6,              /**< Timer is busy */
    TIMER_ERROR_TIMEOUT = -7,           /**< Operation timeout */
    TIMER_ERROR_HARDWARE = -8,          /**< Hardware error */
    TIMER_ERROR_NO_MEMORY = -9,         /**< Memory allocation failed */
    TIMER_ERROR_INVALID_PARAM = -10     /**< Invalid parameter */
} timer_error_t;

/** @} */ // end of hal_timer group

#ifdef __cplusplus
}
#endif

#endif /* HAL_TIMER_H */