/**
 * @file main.c
 * @brief Hello World Application for SES-imagotag E300
 * 
 * This is a simple example application that demonstrates basic functionality
 * of the SES-imagotag E300 open firmware platform.
 */

#include "ses_sdk.h"
#include "utilities/error.h"
#include <stdint.h>
#include <stdbool.h>

/* Application configuration */
typedef struct {
    uint32_t blink_interval_ms;
    bool enable_display;
    bool enable_ble;
    const char *message;
} app_config_t;

static const app_config_t app_config = {
    .blink_interval_ms = 1000,
    .enable_display = true,
    .enable_ble = false,  /* Disabled in simple example */
    .message = "Hello SES-imagotag!",
};

/* Function prototypes */
static void system_init(void);
static void gpio_init(void);
static void display_init(void);
static void application_loop(void);
static void handle_errors(void);

/**
 * @brief Main application entry point
 */
int main(void)
{
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Application starting");
    
    /* Initialize system */
    system_init();
    
    /* Initialize GPIO */
    gpio_init();
    
    /* Initialize display if enabled */
    if (app_config.enable_display) {
        display_init();
    }
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Application initialized");
    
    /* Main application loop */
    while (1) {
        application_loop();
        handle_errors();
    }
    
    /* Should never reach here */
    return 0;
}

/**
 * @brief Initialize system components
 */
static void system_init(void)
{
    sdk_system_config_t sdk_config = {
        .system_clock_hz = 64000000,  /* 64 MHz */
        .peripheral_clock_hz = 32000000, /* 32 MHz */
        .display_config = {
            .width = 248,
            .height = 128,
            .rotation = DISPLAY_ROTATION_0,
            .refresh_mode = DISPLAY_REFRESH_FULL,
            .spi_speed_hz = 1000000,
            .spi_mode = 0,
            .use_hardware_reset = true,
            .use_busy_pin = true,
            .default_timeout_ms = 5000,
        },
        .ble_config = {
            .role = BLE_ROLE_PERIPHERAL,
            .addr = {{0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}, BLE_ADDR_TYPE_PUBLIC},
            .device_name = "SES-E300-Hello",
            .mtu = 247,
            .preferred_phy = BLE_PHY_1M,
            .tx_power = 0,
            .event_queue_size = 16,
        },
        .heap_size = 8192,
        .stack_size = 8192,
        .enable_debug = true,
        .enable_logging = true,
    };
    
    /* Initialize SDK with display only (simpler for hello world) */
    sdk_error_t result = sdk_init(&sdk_config, 
                                  SDK_INIT_FLAG_HAL | SDK_INIT_FLAG_DISPLAY);
    if (result != SDK_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "SDK initialization failed: %d", result);
        /* Try to continue with limited functionality */
    }
    
    /* Initialize error handling */
    if (!error_init()) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "Error system initialization failed");
    }
}

/**
 * @brief Initialize GPIO for LED control
 */
static void gpio_init(void)
{
    /* Configure LED pin (if available) */
    gpio_config_t led_config = {
        .pin = GPIO_PIN_LED,
        .mode = GPIO_MODE_OUTPUT_PP,
        .pull = GPIO_PULL_NONE,
        .speed = GPIO_SPEED_LOW,
    };
    
    if (hal_gpio_init(&led_config) != GPIO_OK) {
        ERROR_WARNING(ERROR_DOMAIN_HAL, ERROR_SYSTEM_HARDWARE,
                     "Failed to initialize LED GPIO");
    }
}

/**
 * @brief Initialize display
 */
static void display_init(void)
{
    display_error_t result = display_init(NULL);
    if (result != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, result,
                     "Display initialization failed: %d", result);
        return;
    }
    
    /* Clear display */
    if (display_clear(DISPLAY_COLOR_WHITE) != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_SYSTEM_HARDWARE,
                     "Failed to clear display");
    }
    
    /* Draw welcome message */
    if (display_draw_string(10, 20, app_config.message,
                           &font_8x16, DISPLAY_COLOR_BLACK) != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_SYSTEM_HARDWARE,
                     "Failed to draw text");
    }
    
    /* Update display */
    if (display_update(DISPLAY_REFRESH_FULL) != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_SYSTEM_HARDWARE,
                     "Failed to update display");
    }
    
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0, "Display initialized");
}

/**
 * @brief Main application loop
 */
static void application_loop(void)
{
    static uint32_t last_blink_time = 0;
    static bool led_state = false;
    
    /* Get current system time */
    uint32_t current_time = sdk_get_system_time();
    
    /* Blink LED at configured interval */
    if (current_time - last_blink_time >= app_config.blink_interval_ms) {
        last_blink_time = current_time;
        
        /* Toggle LED */
        led_state = !led_state;
        if (hal_gpio_write(GPIO_PIN_LED, 
                          led_state ? GPIO_PIN_SET : GPIO_PIN_RESET) != GPIO_OK) {
            ERROR_WARNING(ERROR_DOMAIN_HAL, ERROR_SYSTEM_HARDWARE,
                         "Failed to toggle LED");
        }
        
        /* Update display counter */
        if (app_config.enable_display) {
            static uint32_t counter = 0;
            char counter_str[32];
            
            counter++;
            snprintf(counter_str, sizeof(counter_str), "Count: %lu", counter);
            
            /* Clear previous counter area */
            display_rect_t clear_rect = {10, 40, 100, 20};
            if (display_draw_rect(clear_rect.x, clear_rect.y,
                                 clear_rect.width, clear_rect.height,
                                 DISPLAY_COLOR_WHITE, true) == DISPLAY_OK) {
                /* Draw new counter */
                if (display_draw_string(10, 40, counter_str,
                                       &font_8x12, DISPLAY_COLOR_BLACK) == DISPLAY_OK) {
                    /* Partial update for better performance */
                    display_update_partial(&clear_rect, DISPLAY_REFRESH_PARTIAL);
                }
            }
        }
        
        /* Print status to debug output */
        sdk_debug_printf("LED: %s, Uptime: %lu ms\r\n",
                        led_state ? "ON" : "OFF", current_time);
    }
    
    /* Handle BLE if enabled */
    if (app_config.enable_ble) {
        /* BLE functionality would go here */
        /* For hello world example, BLE is disabled */
    }
    
    /* Small delay to reduce CPU usage */
    sdk_delay_ms(10);
}

/**
 * @brief Handle any accumulated errors
 */
static void handle_errors(void)
{
    static uint32_t last_error_check = 0;
    uint32_t current_time = sdk_get_system_time();
    
    /* Check for errors every second */
    if (current_time - last_error_check >= 1000) {
        last_error_check = current_time;
        
        if (error_has_occurred(ERROR_SEVERITY_ERROR)) {
            error_info_t last_error;
            if (error_get_last(&last_error)) {
                sdk_debug_printf("Last error: %s (%s) at %s:%lu\r\n",
                                last_error.message,
                                error_severity_to_string(last_error.severity),
                                last_error.file, last_error.line);
            }
        }
    }
}

/**
 * @brief Weak interrupt handlers that can be overridden
 */

/* System tick handler - can be used for timing */
void SysTick_Handler(void)
{
    /* System tick handler - can be implemented for precise timing */
}

/* Button interrupt handler (if button exists) */
void EXTI0_IRQHandler(void)
{
    /* Handle button press */
    sdk_debug_printf("Button pressed!\r\n");
    
    /* Clear interrupt flag */
    if (hal_gpio_clear_interrupt(GPIO_PIN_BUTTON) != GPIO_OK) {
        ERROR_WARNING(ERROR_DOMAIN_HAL, ERROR_SYSTEM_HARDWARE,
                     "Failed to clear button interrupt");
    }
}

/* Default handler for unused interrupts */
void Default_Handler(void)
{
    /* Get the interrupt number */
    uint32_t *ipsr = (uint32_t *)0xE000ED04;
    uint32_t interrupt_number = (*ipsr) & 0x1FF;
    
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_HARDWARE,
                 "Unhandled interrupt: %lu", interrupt_number);
    
    /* Infinite loop to catch unexpected interrupts */
    while (1) {
        /* Wait for debugger or reset */
    }
}