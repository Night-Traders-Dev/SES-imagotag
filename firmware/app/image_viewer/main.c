/**
 * @file main.c
 * @brief Image Viewer Application for SES-imagotag E300
 * 
 * Demonstrates advanced display capabilities including:
 * - Image rendering
 * - Partial updates
 * - Animation
 * - Power management
 */

#include "ses_sdk.h"
#include "utilities/error.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* Test image data (simple checkerboard pattern) */
static const uint8_t test_image[3968] = {
    /* 248x128 pixels = 3968 bytes
     * This would be replaced with actual image data in production
     */
    0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x55,
    /* ... rest of image data ... */
};

/* Application modes */
typedef enum {
    MODE_IMAGE_VIEWER = 0,
    MODE_ANIMATION,
    MODE_DIAGNOSTICS,
    MODE_POWER_SAVE
} app_mode_t;

/* Application configuration */
typedef struct {
    app_mode_t mode;
    uint32_t update_interval_ms;
    bool partial_updates;
    bool power_save;
    uint8_t contrast;
    uint8_t brightness;
} app_config_t;

/* Application state */
typedef struct {
    app_config_t config;
    uint32_t frame_count;
    uint32_t last_update_time;
    bool display_on;
    uint8_t current_image;
    uint16_t animation_frame;
} app_state_t;

/* Function prototypes */
static void system_init(void);
static void display_init(void);
static void load_next_image(void);
static void draw_current_image(void);
static void run_animation(void);
static void show_diagnostics(void);
static void update_display(void);
static void handle_power_management(void);
static void log_status(void);

/* Global state */
static app_state_t state = {
    .config = {
        .mode = MODE_IMAGE_VIEWER,
        .update_interval_ms = 5000,
        .partial_updates = true,
        .power_save = true,
        .contrast = 100,
        .brightness = 100
    },
    .frame_count = 0,
    .last_update_time = 0,
    .display_on = true,
    .current_image = 0,
    .animation_frame = 0
};

/**
 * @brief Main application entry point
 */
int main(void)
{
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Image Viewer starting");
    
    /* Initialize system */
    system_init();
    
    /* Initialize display */
    display_init();
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Image Viewer initialized");
    
    /* Main application loop */
    while (1) {
        switch (state.config.mode) {
            case MODE_IMAGE_VIEWER:
                load_next_image();
                draw_current_image();
                break;
                
            case MODE_ANIMATION:
                run_animation();
                break;
                
            case MODE_DIAGNOSTICS:
                show_diagnostics();
                break;
                
            case MODE_POWER_SAVE:
                handle_power_management();
                break;
        }
        
        /* Update display if needed */
        update_display();
        
        /* Handle power management */
        if (state.config.power_save) {
            handle_power_management();
        }
        
        /* Log status periodically */
        log_status();
        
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
            .default_timeout_ms = 10000,
        },
        .ble_config = {
            .role = BLE_ROLE_PERIPHERAL,
            .addr = {{0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF}, BLE_ADDR_TYPE_PUBLIC},
            .device_name = "SES-E300-Viewer",
            .mtu = 247,
            .preferred_phy = BLE_PHY_1M,
            .tx_power = 0,
            .event_queue_size = 16,
        },
        .heap_size = 16384,
        .stack_size = 8192,
        .enable_debug = true,
        .enable_logging = true,
    };
    
    /* Initialize SDK */
    sdk_error_t result = sdk_init(&sdk_config, 
                                  SDK_INIT_FLAG_HAL | SDK_INIT_FLAG_DISPLAY);
    if (result != SDK_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "SDK initialization failed: %d", result);
    }
    
    /* Initialize error handling */
    if (!error_init()) {
        ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                      "Error system initialization failed");
    }
}

/**
 * @brief Initialize display
 */
static void display_init(void)
{
    display_config_t display_cfg = {
        .width = DISPLAY_WIDTH,
        .height = DISPLAY_HEIGHT,
        .rotation = DISPLAY_ROTATION_0,
        .refresh_mode = DISPLAY_REFRESH_PARTIAL,
        .spi_speed_hz = 2000000,
        .spi_mode = 0,
        .use_hardware_reset = true,
        .use_busy_pin = true,
        .default_timeout_ms = 10000,
    };
    
    display_error_t result = display_init(&display_cfg);
    if (result != DISPLAY_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_DISPLAY, result,
                      "Display initialization failed: %d", result);
    }
    
    /* Clear display */
    if (display_clear(DISPLAY_COLOR_WHITE) != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_SYSTEM_HARDWARE,
                     "Failed to clear display");
    }
    
    /* Show welcome message */
    display_draw_string(10, 10, "SES-imagotag", &font_12x16, DISPLAY_COLOR_BLACK);
    display_draw_string(10, 30, "Image Viewer", &font_8x12, DISPLAY_COLOR_BLACK);
    display_draw_string(10, 50, "Initializing...", &font_6x8, DISPLAY_COLOR_BLACK);
    
    display_update(DISPLAY_REFRESH_FULL);
    
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0, "Display initialized");
}

/**
 * @brief Load next image for display
 */
static void load_next_image(void)
{
    static uint32_t last_image_change = 0;
    uint32_t current_time = sdk_get_system_time();
    
    /* Change image every update interval */
    if (current_time - last_image_change >= state.config.update_interval_ms) {
        last_image_change = current_time;
        
        /* Cycle through 4 virtual images */
        state.current_image = (state.current_image + 1) % 4;
        
        ERROR_DEBUG(ERROR_DOMAIN_APPLICATION, 0, 
                   "Loading image %u", state.current_image);
    }
}

/**
 * @brief Draw current image to display
 */
static void draw_current_image(void)
{
    display_rect_t update_region = {0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT};
    
    /* Clear area where we'll draw */
    if (display_draw_rect(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT,
                         DISPLAY_COLOR_WHITE, true) != DISPLAY_OK) {
        ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_SYSTEM_HARDWARE,
                     "Failed to clear display area");
        return;
    }
    
    /* Draw based on current image mode */
    switch (state.current_image) {
        case 0: /* Checkerboard */
            for (uint16_t y = 0; y < DISPLAY_HEIGHT; y += 16) {
                for (uint16_t x = 0; x < DISPLAY_WIDTH; x += 16) {
                    bool black = ((x / 16) + (y / 16)) % 2 == 0;
                    display_draw_rect(x, y, 16, 16,
                                     black ? DISPLAY_COLOR_BLACK : DISPLAY_COLOR_WHITE,
                                     true);
                }
            }
            break;
            
        case 1: /* Gradient */
            for (uint16_t y = 0; y < DISPLAY_HEIGHT; y++) {
                uint16_t width = (y * DISPLAY_WIDTH) / DISPLAY_HEIGHT;
                display_draw_line(0, y, width, y, DISPLAY_COLOR_BLACK);
            }
            break;
            
        case 2: /* Circles */
            for (uint16_t i = 0; i < 5; i++) {
                uint16_t x = 40 + (i * 40);
                uint16_t y = 64;
                uint16_t radius = 15 + (i * 5);
                display_draw_circle(x, y, radius, DISPLAY_COLOR_BLACK, false);
            }
            break;
            
        case 3: /* Text pattern */
            display_draw_string(10, 10, "Image Viewer Demo", &font_8x12, DISPLAY_COLOR_BLACK);
            display_draw_string(10, 30, "Frame:", &font_6x8, DISPLAY_COLOR_BLACK);
            
            char frame_str[32];
            snprintf(frame_str, sizeof(frame_str), "%lu", state.frame_count);
            display_draw_string(50, 30, frame_str, &font_6x8, DISPLAY_COLOR_BLACK);
            
            display_draw_string(10, 50, "Mode: Image View", &font_6x8, DISPLAY_COLOR_BLACK);
            break;
    }
    
    /* Update display */
    if (state.config.partial_updates) {
        display_update_partial(&update_region, DISPLAY_REFRESH_PARTIAL);
    } else {
        display_update(DISPLAY_REFRESH_FULL);
    }
    
    state.frame_count++;
}

/**
 * @brief Run simple animation
 */
static void run_animation(void)
{
    display_rect_t update_region = {0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT};
    
    /* Clear display */
    display_draw_rect(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT,
                     DISPLAY_COLOR_WHITE, true);
    
    /* Draw animated elements */
    uint16_t ball_x = (state.animation_frame * 4) % DISPLAY_WIDTH;
    uint16_t ball_y = 64 + (int16_t)(sin(state.animation_frame * 0.1) * 40);
    
    /* Draw ball */
    display_draw_circle(ball_x, ball_y, 10, DISPLAY_COLOR_BLACK, true);
    
    /* Draw frame counter */
    char anim_str[32];
    snprintf(anim_str, sizeof(anim_str), "Frame: %u", state.animation_frame);
    display_draw_string(10, 10, anim_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Update display */
    if (state.config.partial_updates) {
        /* Only update area around the ball for efficiency */
        update_region.x = ball_x > 20 ? ball_x - 20 : 0;
        update_region.y = ball_y > 20 ? ball_y - 20 : 0;
        update_region.width = 40;
        update_region.height = 40;
        
        display_update_partial(&update_region, DISPLAY_REFRESH_PARTIAL);
    } else {
        display_update(DISPLAY_REFRESH_FAST);
    }
    
    state.animation_frame++;
    state.frame_count++;
}

/**
 * @brief Show diagnostic information
 */
static void show_diagnostics(void)
{
    display_rect_t update_region = {0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT};
    
    /* Clear display */
    display_draw_rect(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT,
                     DISPLAY_COLOR_WHITE, true);
    
    /* Get system status */
    sdk_system_status_t sys_status;
    sdk_get_system_status(&sys_status);
    
    /* Draw diagnostic information */
    display_draw_string(10, 10, "Diagnostics", &font_8x12, DISPLAY_COLOR_BLACK);
    
    char info_str[64];
    
    snprintf(info_str, sizeof(info_str), "Uptime: %lu ms", sys_status.uptime_ms);
    display_draw_string(10, 30, info_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    snprintf(info_str, sizeof(info_str), "Battery: %u%%", sys_status.battery_percent);
    display_draw_string(10, 45, info_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    snprintf(info_str, sizeof(info_str), "Temp: %d C", sys_status.temperature_c);
    display_draw_string(10, 60, info_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    snprintf(info_str, sizeof(info_str), "Free RAM: %lu B", sys_status.free_heap);
    display_draw_string(10, 75, info_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    snprintf(info_str, sizeof(info_str), "Frames: %lu", state.frame_count);
    display_draw_string(10, 90, info_str, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Update display */
    display_update(state.config.partial_updates ? DISPLAY_REFRESH_PARTIAL : DISPLAY_REFRESH_FULL);
    
    state.frame_count++;
}

/**
 * @brief Handle power management
 */
static void handle_power_management(void)
{
    static uint32_t last_activity = 0;
    uint32_t current_time = sdk_get_system_time();
    
    /* Turn off display after 30 seconds of inactivity */
    if (state.display_on && (current_time - last_activity > 30000)) {
        display_set_power_state(DISPLAY_POWER_SLEEP);
        state.display_on = false;
        ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Display sleep");
    }
    
    /* Update activity time on display updates */
    if (current_time - state.last_update_time < 1000) {
        last_activity = current_time;
        
        /* Wake display if it was sleeping */
        if (!state.display_on) {
            display_set_power_state(DISPLAY_POWER_ACTIVE);
            state.display_on = true;
            ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Display wake");
        }
    }
}

/**
 * @brief Update display if needed
 */
static void update_display(void)
{
    uint32_t current_time = sdk_get_system_time();
    
    /* Check if it's time for an update */
    if (current_time - state.last_update_time >= state.config.update_interval_ms) {
        state.last_update_time = current_time;
        
        /* Perform update based on mode */
        switch (state.config.mode) {
            case MODE_IMAGE_VIEWER:
            case MODE_ANIMATION:
            case MODE_DIAGNOSTICS:
                /* Updates handled in mode-specific functions */
                break;
                
            case MODE_POWER_SAVE:
                /* Minimal updates in power save mode */
                if (current_time % 60000 < 1000) { /* Update once per minute */
                    log_status();
                }
                break;
        }
    }
}

/**
 * @brief Log status periodically
 */
static void log_status(void)
{
    static uint32_t last_log_time = 0;
    uint32_t current_time = sdk_get_system_time();
    
    if (current_time - last_log_time >= 10000) { /* Log every 10 seconds */
        last_log_time = current_time;
        
        sdk_debug_printf("Image Viewer Status:\n");
        sdk_debug_printf("  Mode: %u, Frame: %lu\n", state.config.mode, state.frame_count);
        sdk_debug_printf("  Display: %s\n", state.display_on ? "ON" : "SLEEP");
        
        /* Get and log system status */
        sdk_system_status_t sys_status;
        if (sdk_get_system_status(&sys_status) == SDK_OK) {
            sdk_debug_printf("  Battery: %u%%, Temp: %dC\n",
                           sys_status.battery_percent, sys_status.temperature_c);
            sdk_debug_printf("  Free RAM: %lu/%lu B\n",
                           sys_status.free_heap, sys_status.min_free_heap);
        }
    }
}

/**
 * @brief System tick handler
 */
void SysTick_Handler(void)
{
    /* Can be used for precise timing if needed */
}

/**
 * @brief Default interrupt handler
 */
void Default_Handler(void)
{
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_HARDWARE,
                 "Unhandled interrupt");
}