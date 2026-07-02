/**
 * @file main.c
 * @brief Diagnostics Application for SES-imagotag E300
 * 
 * Comprehensive hardware diagnostics and testing tool.
 * Tests all major subsystems and provides detailed status reports.
 */

#include "ses_sdk.h"
#include "utilities/error.h"
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

/* Test types */
typedef enum {
    TEST_DISPLAY = 0,
    TEST_BLE,
    TEST_FLASH,
    TEST_BATTERY,
    TEST_GPIO,
    TEST_SPI,
    TEST_TIMER,
    TEST_RTC,
    TEST_ALL,
    TEST_NONE
} test_type_t;

/* Test results */
typedef enum {
    TEST_PASS = 0,
    TEST_FAIL,
    TEST_SKIP,
    TEST_IN_PROGRESS
} test_result_t;

/* Test case structure */
typedef struct {
    const char *name;
    test_type_t type;
    test_result_t result;
    uint32_t duration_ms;
    const char *details;
} test_case_t;

/* Diagnostic configuration */
typedef struct {
    bool run_on_startup;
    bool detailed_output;
    bool stop_on_failure;
    uint32_t timeout_ms;
    uint8_t repeat_count;
} diag_config_t;

/* Diagnostic state */
typedef struct {
    diag_config_t config;
    test_case_t *tests;
    uint32_t test_count;
    uint32_t current_test;
    uint32_t pass_count;
    uint32_t fail_count;
    uint32_t skip_count;
    uint32_t start_time;
    bool in_progress;
} diag_state_t;

/* Test cases */
static test_case_t test_cases[] = {
    /* Display tests */
    {"Display Init", TEST_DISPLAY, TEST_IN_PROGRESS, 0, ""},
    {"Display Clear", TEST_DISPLAY, TEST_IN_PROGRESS, 0, ""},
    {"Display Text", TEST_DISPLAY, TEST_IN_PROGRESS, 0, ""},
    {"Display Graphics", TEST_DISPLAY, TEST_IN_PROGRESS, 0, ""},
    {"Display Update", TEST_DISPLAY, TEST_IN_PROGRESS, 0, ""},
    
    /* BLE tests */
    {"BLE Init", TEST_BLE, TEST_IN_PROGRESS, 0, ""},
    {"BLE Advertise", TEST_BLE, TEST_IN_PROGRESS, 0, ""},
    {"BLE Connect", TEST_BLE, TEST_IN_PROGRESS, 0, ""},
    {"BLE Data", TEST_BLE, TEST_IN_PROGRESS, 0, ""},
    
    /* Flash tests */
    {"Flash Init", TEST_FLASH, TEST_IN_PROGRESS, 0, ""},
    {"Flash Read", TEST_FLASH, TEST_IN_PROGRESS, 0, ""},
    {"Flash Write", TEST_FLASH, TEST_IN_PROGRESS, 0, ""},
    {"Flash Erase", TEST_FLASH, TEST_IN_PROGRESS, 0, ""},
    
    /* Battery tests */
    {"Battery Init", TEST_BATTERY, TEST_IN_PROGRESS, 0, ""},
    {"Battery Voltage", TEST_BATTERY, TEST_IN_PROGRESS, 0, ""},
    {"Battery Current", TEST_BATTERY, TEST_IN_PROGRESS, 0, ""},
    {"Battery Temp", TEST_BATTERY, TEST_IN_PROGRESS, 0, ""},
    
    /* GPIO tests */
    {"GPIO Init", TEST_GPIO, TEST_IN_PROGRESS, 0, ""},
    {"GPIO Read", TEST_GPIO, TEST_IN_PROGRESS, 0, ""},
    {"GPIO Write", TEST_GPIO, TEST_IN_PROGRESS, 0, ""},
    {"GPIO Interrupt", TEST_GPIO, TEST_IN_PROGRESS, 0, ""},
    
    /* Other peripheral tests */
    {"SPI Test", TEST_SPI, TEST_IN_PROGRESS, 0, ""},
    {"Timer Test", TEST_TIMER, TEST_IN_PROGRESS, 0, ""},
    {"RTC Test", TEST_RTC, TEST_IN_PROGRESS, 0, ""},
};

/* Global state */
static diag_state_t state = {
    .config = {
        .run_on_startup = true,
        .detailed_output = true,
        .stop_on_failure = false,
        .timeout_ms = 30000,
        .repeat_count = 1
    },
    .tests = test_cases,
    .test_count = sizeof(test_cases) / sizeof(test_cases[0]),
    .current_test = 0,
    .pass_count = 0,
    .fail_count = 0,
    .skip_count = 0,
    .start_time = 0,
    .in_progress = false
};

/* Function prototypes */
static void system_init(void);
static void display_init(void);
static void run_diagnostics(void);
static void run_test(test_case_t *test);
static void display_results(void);
static void log_test_result(const test_case_t *test);
static void update_progress(void);
static void handle_user_input(void);

/* Test implementations */
static bool test_display_init(test_case_t *test);
static bool test_display_clear(test_case_t *test);
static bool test_display_text(test_case_t *test);
static bool test_display_graphics(test_case_t *test);
static bool test_display_update(test_case_t *test);
static bool test_ble_init(test_case_t *test);
static bool test_ble_advertise(test_case_t *test);
static bool test_flash_init(test_case_t *test);
static bool test_flash_read(test_case_t *test);
static bool test_battery_init(test_case_t *test);
static bool test_battery_voltage(test_case_t *test);
static bool test_gpio_init(test_case_t *test);
static bool test_gpio_read(test_case_t *test);

/**
 * @brief Main application entry point
 */
int main(void)
{
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Diagnostics starting");
    
    /* Initialize system */
    system_init();
    
    /* Initialize display */
    display_init();
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Diagnostics initialized");
    
    /* Run diagnostics if configured */
    if (state.config.run_on_startup) {
        run_diagnostics();
    }
    
    /* Main loop for interactive use */
    while (1) {
        handle_user_input();
        sdk_delay_ms(100);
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
            .device_name = "SES-E300-Diag",
            .mtu = 247,
            .preferred_phy = BLE_PHY_1M,
            .tx_power = 0,
            .event_queue_size = 16,
        },
        .heap_size = 32768,
        .stack_size = 16384,
        .enable_debug = true,
        .enable_logging = true,
    };
    
    /* Initialize SDK with all features */
    sdk_error_t result = sdk_init(&sdk_config, SDK_INIT_FLAG_ALL);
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
 * @brief Initialize display for diagnostics
 */
static void display_init(void)
{
    display_error_t result = display_init(NULL);
    if (result != DISPLAY_OK) {
        ERROR_CRITICAL(ERROR_DOMAIN_DISPLAY, result,
                      "Display initialization failed: %d", result);
    }
    
    /* Clear and show diagnostic header */
    display_clear(DISPLAY_COLOR_WHITE);
    display_draw_string(10, 10, "SES-imagotag", &font_12x16, DISPLAY_COLOR_BLACK);
    display_draw_string(10, 30, "Diagnostics", &font_8x12, DISPLAY_COLOR_BLACK);
    display_draw_string(10, 50, "Initializing...", &font_6x8, DISPLAY_COLOR_BLACK);
    
    display_update(DISPLAY_REFRESH_FULL);
    
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0, "Display initialized");
}

/**
 * @brief Run complete diagnostic suite
 */
static void run_diagnostics(void)
{
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Starting diagnostics");
    
    state.in_progress = true;
    state.start_time = sdk_get_system_time();
    state.pass_count = 0;
    state.fail_count = 0;
    state.skip_count = 0;
    
    /* Clear display and show test header */
    display_clear(DISPLAY_COLOR_WHITE);
    display_draw_string(10, 10, "Running Tests", &font_8x12, DISPLAY_COLOR_BLACK);
    display_update(DISPLAY_REFRESH_FULL);
    
    /* Run all tests */
    for (state.current_test = 0; state.current_test < state.test_count; state.current_test++) {
        test_case_t *test = &state.tests[state.current_test];
        
        /* Update progress display */
        update_progress();
        
        /* Run the test */
        run_test(test);
        
        /* Log result */
        log_test_result(test);
        
        /* Stop on failure if configured */
        if (state.config.stop_on_failure && test->result == TEST_FAIL) {
            ERROR_WARNING(ERROR_DOMAIN_APPLICATION, 0, "Stopping on test failure");
            break;
        }
        
        /* Check timeout */
        uint32_t elapsed = sdk_get_system_time() - state.start_time;
        if (elapsed > state.config.timeout_ms) {
            ERROR_WARNING(ERROR_DOMAIN_APPLICATION, 0, "Diagnostics timeout");
            break;
        }
    }
    
    /* Mark remaining tests as skipped */
    for (uint32_t i = state.current_test; i < state.test_count; i++) {
        state.tests[i].result = TEST_SKIP;
        state.skip_count++;
    }
    
    /* Display final results */
    display_results();
    
    state.in_progress = false;
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, 
              "Diagnostics complete: %u pass, %u fail, %u skip",
              state.pass_count, state.fail_count, state.skip_count);
}

/**
 * @brief Run a single test
 */
static void run_test(test_case_t *test)
{
    uint32_t start_time = sdk_get_system_time();
    bool success = false;
    
    ERROR_DEBUG(ERROR_DOMAIN_APPLICATION, 0, "Running test: %s", test->name);
    
    /* Run test based on type */
    switch (test->type) {
        case TEST_DISPLAY:
            if (strstr(test->name, "Init")) success = test_display_init(test);
            else if (strstr(test->name, "Clear")) success = test_display_clear(test);
            else if (strstr(test->name, "Text")) success = test_display_text(test);
            else if (strstr(test->name, "Graphics")) success = test_display_graphics(test);
            else if (strstr(test->name, "Update")) success = test_display_update(test);
            break;
            
        case TEST_BLE:
            if (strstr(test->name, "Init")) success = test_ble_init(test);
            else if (strstr(test->name, "Advertise")) success = test_ble_advertise(test);
            break;
            
        case TEST_FLASH:
            if (strstr(test->name, "Init")) success = test_flash_init(test);
            else if (strstr(test->name, "Read")) success = test_flash_read(test);
            break;
            
        case TEST_BATTERY:
            if (strstr(test->name, "Init")) success = test_battery_init(test);
            else if (strstr(test->name, "Voltage")) success = test_battery_voltage(test);
            break;
            
        case TEST_GPIO:
            if (strstr(test->name, "Init")) success = test_gpio_init(test);
            else if (strstr(test->name, "Read")) success = test_gpio_read(test);
            break;
            
        default:
            test->details = "Test not implemented";
            break;
    }
    
    /* Calculate duration and set result */
    test->duration_ms = sdk_get_system_time() - start_time;
    test->result = success ? TEST_PASS : TEST_FAIL;
    
    /* Update counters */
    if (success) {
        state.pass_count++;
    } else {
        state.fail_count++;
    }
}

/**
 * @brief Display test: Initialize display
 */
static bool test_display_init(test_case_t *test)
{
    display_error_t result = display_init(NULL);
    
    if (result == DISPLAY_OK) {
        test->details = "Display initialized successfully";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Display init failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Display test: Clear display
 */
static bool test_display_clear(test_case_t *test)
{
    display_error_t result = display_clear(DISPLAY_COLOR_WHITE);
    
    if (result == DISPLAY_OK) {
        test->details = "Display cleared successfully";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Display clear failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Display test: Draw text
 */
static bool test_display_text(test_case_t *test)
{
    bool all_ok = true;
    char details[128] = "";
    
    /* Test different fonts */
    display_error_t result;
    
    result = display_draw_string(10, 20, "Diagnostics", &font_8x12, DISPLAY_COLOR_BLACK);
    if (result != DISPLAY_OK) {
        strcat(details, "Font 8x12 failed ");
        all_ok = false;
    }
    
    result = display_draw_string(10, 40, "Test Text", &font_6x8, DISPLAY_COLOR_BLACK);
    if (result != DISPLAY_OK) {
        strcat(details, "Font 6x8 failed ");
        all_ok = false;
    }
    
    /* Update display to show text */
    if (all_ok) {
        result = display_update(DISPLAY_REFRESH_FULL);
        if (result != DISPLAY_OK) {
            strcat(details, "Update failed ");
            all_ok = false;
        }
    }
    
    if (all_ok) {
        test->details = "Text drawing tests passed";
    } else {
        test->details = details;
    }
    
    return all_ok;
}

/**
 * @brief Display test: Draw graphics
 */
static bool test_display_graphics(test_case_t *test)
{
    bool all_ok = true;
    char details[128] = "";
    
    /* Test different graphics primitives */
    display_error_t result;
    
    /* Line */
    result = display_draw_line(10, 60, 100, 60, DISPLAY_COLOR_BLACK);
    if (result != DISPLAY_OK) {
        strcat(details, "Line failed ");
        all_ok = false;
    }
    
    /* Rectangle */
    result = display_draw_rect(10, 70, 50, 30, DISPLAY_COLOR_BLACK, false);
    if (result != DISPLAY_OK) {
        strcat(details, "Rectangle failed ");
        all_ok = false;
    }
    
    /* Circle */
    result = display_draw_circle(80, 85, 15, DISPLAY_COLOR_BLACK, false);
    if (result != DISPLAY_OK) {
        strcat(details, "Circle failed ");
        all_ok = false;
    }
    
    if (all_ok) {
        test->details = "Graphics tests passed";
    } else {
        test->details = details;
    }
    
    return all_ok;
}

/**
 * @brief Display test: Update display
 */
static bool test_display_update(test_case_t *test)
{
    display_error_t result;
    bool all_ok = true;
    char details[128] = "";
    
    /* Test full update */
    result = display_update(DISPLAY_REFRESH_FULL);
    if (result != DISPLAY_OK) {
        strcat(details, "Full update failed ");
        all_ok = false;
    }
    
    /* Test partial update if supported */
    uint32_t capabilities = display_get_capabilities();
    if (capabilities & DISPLAY_CAP_PARTIAL_REFRESH) {
        display_rect_t region = {50, 50, 100, 50};
        result = display_update_partial(&region, DISPLAY_REFRESH_PARTIAL);
        if (result != DISPLAY_OK) {
            strcat(details, "Partial update failed ");
            all_ok = false;
        }
    }
    
    if (all_ok) {
        test->details = "Display update tests passed";
    } else {
        test->details = details;
    }
    
    return all_ok;
}

/**
 * @brief BLE test: Initialize BLE
 */
static bool test_ble_init(test_case_t *test)
{
    ble_error_t result = ble_init(NULL);
    
    if (result == BLE_OK) {
        test->details = "BLE initialized successfully";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "BLE init failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief BLE test: Start advertising
 */
static bool test_ble_advertise(test_case_t *test)
{
    /* Simple advertising test */
    uint8_t adv_data[] = {0x02, 0x01, 0x06, 0x03, 0x03, 0x12, 0x18};
    uint8_t scan_rsp[] = {0x0D, 0x09, 'S', 'E', 'S', '-', 'D', 'i', 'a', 'g', 'n', 'o', 's', 't', 'i', 'c'};
    
    ble_error_t result = ble_start_advertising(adv_data, sizeof(adv_data),
                                               scan_rsp, sizeof(scan_rsp),
                                               NULL);
    
    if (result == BLE_OK) {
        /* Stop advertising after a short time */
        sdk_delay_ms(1000);
        ble_stop_advertising();
        
        test->details = "BLE advertising test passed";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "BLE advertise failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Flash test: Initialize flash
 */
static bool test_flash_init(test_case_t *test)
{
    flash_error_t result = flash_init(NULL);
    
    if (result == FLASH_OK) {
        test->details = "Flash initialized successfully";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Flash init failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Flash test: Read flash
 */
static bool test_flash_read(test_case_t *test)
{
    uint8_t buffer[16];
    int result = flash_read(0x00080000, buffer, sizeof(buffer));
    
    if (result == sizeof(buffer)) {
        test->details = "Flash read test passed";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Flash read failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Battery test: Initialize battery monitor
 */
static bool test_battery_init(test_case_t *test)
{
    battery_error_t result = battery_init(NULL);
    
    if (result == BATTERY_OK) {
        test->details = "Battery monitor initialized";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Battery init failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief Battery test: Read voltage
 */
static bool test_battery_voltage(test_case_t *test)
{
    int32_t voltage = battery_get_voltage();
    
    if (voltage > 0) {
        char details[64];
        snprintf(details, sizeof(details), "Battery voltage: %d mV", voltage);
        test->details = details;
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "Battery read failed: %d", voltage);
        test->details = details;
        return false;
    }
}

/**
 * @brief GPIO test: Initialize GPIO
 */
static bool test_gpio_init(test_case_t *test)
{
    /* Test GPIO system initialization */
    int result = hal_gpio_init_system();
    
    if (result == 0) {
        test->details = "GPIO system initialized";
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "GPIO init failed: %d", result);
        test->details = details;
        return false;
    }
}

/**
 * @brief GPIO test: Read GPIO
 */
static bool test_gpio_read(test_case_t *test)
{
    /* Simple GPIO test - try to read a pin */
    gpio_pin_state_t state = hal_gpio_read(GPIO_PIN_0);
    
    if (state >= 0) { /* GPIO_OK is 0, but any non-negative is valid state */
        char details[64];
        snprintf(details, sizeof(details), "GPIO read: %d", state);
        test->details = details;
        return true;
    } else {
        char details[64];
        snprintf(details, sizeof(details), "GPIO read failed: %d", state);
        test->details = details;
        return false;
    }
}

/**
 * @brief Log test result
 */
static void log_test_result(const test_case_t *test)
{
    const char *status_str;
    switch (test->result) {
        case TEST_PASS: status_str = "PASS"; break;
        case TEST_FAIL: status_str = "FAIL"; break;
        case TEST_SKIP: status_str = "SKIP"; break;
        default: status_str = "UNKNOWN"; break;
    }
    
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0,
              "Test %u/%u: %s - %s (%lu ms) - %s",
              state.current_test + 1, state.test_count,
              test->name, status_str, test->duration_ms, test->details);
}

/**
 * @brief Update progress display
 */
static void update_progress(void)
{
    if (!state.config.detailed_output) return;
    
    /* Clear progress area */
    display_rect_t clear_area = {0, 70, DISPLAY_WIDTH, DISPLAY_HEIGHT - 70};
    display_draw_rect(clear_area.x, clear_area.y,
                     clear_area.width, clear_area.height,
                     DISPLAY_COLOR_WHITE, true);
    
    /* Draw progress information */
    char progress[64];
    snprintf(progress, sizeof(progress), "Test %u/%u",
             state.current_test + 1, state.test_count);
    display_draw_string(10, 70, progress, &font_6x8, DISPLAY_COLOR_BLACK);
    
    snprintf(progress, sizeof(progress), "Pass: %u Fail: %u",
             state.pass_count, state.fail_count);
    display_draw_string(10, 85, progress, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Draw current test name */
    const test_case_t *test = &state.tests[state.current_test];
    display_draw_string(10, 100, test->name, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Update display */
    display_update_partial(&clear_area, DISPLAY_REFRESH_PARTIAL);
}

/**
 * @brief Display final results
 */
static void display_results(void)
{
    display_clear(DISPLAY_COLOR_WHITE);
    
    /* Draw header */
    display_draw_string(10, 10, "Diagnostics Complete", &font_8x12, DISPLAY_COLOR_BLACK);
    
    /* Draw results summary */
    char results[64];
    snprintf(results, sizeof(results), "Pass: %u  Fail: %u  Skip: %u",
             state.pass_count, state.fail_count, state.skip_count);
    display_draw_string(10, 30, results, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Calculate total time */
    uint32_t total_time = sdk_get_system_time() - state.start_time;
    snprintf(results, sizeof(results), "Time: %lu ms", total_time);
    display_draw_string(10, 45, results, &font_6x8, DISPLAY_COLOR_BLACK);
    
    /* Show overall status */
    const char *status;
    if (state.fail_count == 0) {
        status = "ALL TESTS PASSED";
        display_draw_string(10, 60, status, &font_8x12, DISPLAY_COLOR_GREEN);
    } else {
        status = "SOME TESTS FAILED";
        display_draw_string(10, 60, status, &font_8x12, DISPLAY_COLOR_RED);
    }
    
    /* Update display */
    display_update(DISPLAY_REFRESH_FULL);
}

/**
 * @brief Handle user input
 */
static void handle_user_input(void)
{
    /* Simple input handling - could be expanded with actual buttons or BLE commands */
    static uint32_t last_button_check = 0;
    uint32_t current_time = sdk_get_system_time();
    
    if (current_time - last_button_check > 1000) {
        last_button_check = current_time;
        
        /* Check for virtual button press (for simulation) */
        /* In real hardware, this would check actual GPIO */
        
        /* If diagnostics not running and button pressed, start them */
        if (!state.in_progress) {
            /* Simulated button press - in real hardware, check GPIO */
            static bool simulated_button = false;
            simulated_button = !simulated_button;
            
            if (simulated_button) {
                run_diagnostics();
            }
        }
    }
}

/**
 * @brief System tick handler
 */
void SysTick_Handler(void)
{
    /* Used for timing if needed */
}

/**
 * @brief Default interrupt handler
 */
void Default_Handler(void)
{
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_HARDWARE,
                 "Unhandled interrupt during diagnostics");
}