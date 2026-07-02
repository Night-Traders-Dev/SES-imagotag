/**
 * @file test_error_system.c
 * @brief Unit tests for error handling system
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

/* Include the actual header */
#include "utilities/error.h"

/* Test helper functions */
static int error_callback_called_count = 0;
static error_info_t last_error_received;

static void test_error_callback(error_info_t *error)
{
    error_callback_called_count++;
    memcpy(&last_error_received, error, sizeof(error_info_t));
}

/* Mock implementations for error system */
static struct {
    error_callback_t callbacks[ERROR_MAX_CALLBACKS];
    int callback_count;
    bool initialized;
} mock_error_state;

bool error_init(void)
{
    memset(&mock_error_state, 0, sizeof(mock_error_state));
    mock_error_state.initialized = true;
    return true;
}

bool error_register_callback(error_callback_t callback)
{
    if (!mock_error_state.initialized) return false;
    if (!callback) return false;
    if (mock_error_state.callback_count >= ERROR_MAX_CALLBACKS) return false;
    
    mock_error_state.callbacks[mock_error_state.callback_count++] = callback;
    return true;
}

void error_clear_callbacks(void)
{
    memset(&mock_error_state.callbacks, 0, sizeof(mock_error_state.callbacks));
    mock_error_state.callback_count = 0;
}

/* Test cases */
static void test_error_init(void)
{
    printf("Testing error_init...\n");
    
    /* First initialization should succeed */
    bool result = error_init();
    assert(result == true);
    assert(mock_error_state.initialized == true);
    assert(mock_error_state.callback_count == 0);
    
    /* Re-initialization should also work (reset state) */
    result = error_init();
    assert(result == true);
    assert(mock_error_state.initialized == true);
    assert(mock_error_state.callback_count == 0);
    
    printf("  ✓ error_init test passed\n");
}

static void test_error_macros(void)
{
    printf("Testing error macros...\n");
    
    error_callback_called_count = 0;
    memset(&last_error_received, 0, sizeof(last_error_received));
    
    /* Initialize error system */
    error_init();
    error_register_callback(test_error_callback);
    
    /* Test ERROR_INFO macro */
    ERROR_INFO(ERROR_DOMAIN_SYSTEM, 0, "Test info message");
    
    assert(error_callback_called_count == 1);
    assert(last_error_received.domain == ERROR_DOMAIN_SYSTEM);
    assert(last_error_received.code == 0);
    assert(last_error_received.severity == ERROR_SEVERITY_INFO);
    assert(strstr(last_error_received.message, "Test info message") != NULL);
    
    /* Test ERROR_WARNING macro */
    error_callback_called_count = 0;
    ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_DISPLAY_COMM_FAILED, 
                  "Display communication failed");
    
    assert(error_callback_called_count == 1);
    assert(last_error_received.domain == ERROR_DOMAIN_DISPLAY);
    assert(last_error_received.code == ERROR_DISPLAY_COMM_FAILED);
    assert(last_error_received.severity == ERROR_SEVERITY_WARNING);
    assert(strstr(last_error_received.message, "Display communication failed") != NULL);
    
    /* Test ERROR_ERROR macro */
    error_callback_called_count = 0;
    ERROR_ERROR(ERROR_DOMAIN_BLE, ERROR_BLE_CONNECTION_FAILED,
                "BLE connection failed: timeout");
    
    assert(error_callback_called_count == 1);
    assert(last_error_received.domain == ERROR_DOMAIN_BLE);
    assert(last_error_received.code == ERROR_BLE_CONNECTION_FAILED);
    assert(last_error_received.severity == ERROR_SEVERITY_ERROR);
    assert(strstr(last_error_received.message, "BLE connection failed: timeout") != NULL);
    
    printf("  ✓ Error macros test passed\n");
}

static void test_error_callback_registration(void)
{
    printf("Testing error callback registration...\n");
    
    error_init();
    
    /* Register first callback */
    bool result = error_register_callback(test_error_callback);
    assert(result == true);
    assert(mock_error_state.callback_count == 1);
    
    /* Register second callback */
    static void dummy_callback(error_info_t *error) { (void)error; }
    result = error_register_callback(dummy_callback);
    assert(result == true);
    assert(mock_error_state.callback_count == 2);
    
    /* Try to register NULL callback */
    result = error_register_callback(NULL);
    assert(result == false);
    assert(mock_error_state.callback_count == 2);
    
    /* Fill up all callback slots */
    error_clear_callbacks();
    assert(mock_error_state.callback_count == 0);
    
    for (int i = 0; i < ERROR_MAX_CALLBACKS; i++) {
        result = error_register_callback(dummy_callback);
        assert(result == true);
    }
    
    assert(mock_error_state.callback_count == ERROR_MAX_CALLBACKS);
    
    /* Try to register one more (should fail) */
    result = error_register_callback(dummy_callback);
    assert(result == false);
    assert(mock_error_state.callback_count == ERROR_MAX_CALLBACKS);
    
    printf("  ✓ Error callback registration test passed\n");
}

static void test_error_multiple_callbacks(void)
{
    printf("Testing multiple error callbacks...\n");
    
    static int callback1_count = 0;
    static int callback2_count = 0;
    static int callback3_count = 0;
    
    static void callback1(error_info_t *error) { (void)error; callback1_count++; }
    static void callback2(error_info_t *error) { (void)error; callback2_count++; }
    static void callback3(error_info_t *error) { (void)error; callback3_count++; }
    
    error_init();
    error_register_callback(callback1);
    error_register_callback(callback2);
    error_register_callback(callback3);
    
    /* Trigger an error */
    callback1_count = callback2_count = callback3_count = 0;
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Test for multiple callbacks");
    
    /* All callbacks should have been called */
    assert(callback1_count == 1);
    assert(callback2_count == 1);
    assert(callback3_count == 1);
    
    printf("  ✓ Multiple error callbacks test passed\n");
}

static void test_error_format_strings(void)
{
    printf("Testing error format strings...\n");
    
    error_callback_called_count = 0;
    error_init();
    error_register_callback(test_error_callback);
    
    /* Test with format specifiers */
    int test_value = 42;
    const char *test_string = "test";
    
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_HARDWARE,
                  "Test with values: %d, %s", test_value, test_string);
    
    assert(error_callback_called_count == 1);
    assert(strstr(last_error_received.message, "Test with values: 42, test") != NULL);
    
    /* Test with longer format string */
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0,
               "Long test message with multiple parameters: %d %d %d %s %c",
               1, 2, 3, "string", 'X');
    
    assert(error_callback_called_count == 1);
    assert(strstr(last_error_received.message, "Long test message") != NULL);
    assert(strstr(last_error_received.message, "1 2 3 string X") != NULL);
    
    printf("  ✓ Error format strings test passed\n");
}

static void test_error_severity_levels(void)
{
    printf("Testing error severity levels...\n");
    
    error_callback_called_count = 0;
    error_init();
    error_register_callback(test_error_callback);
    
    /* Test all severity levels */
    ERROR_DEBUG(ERROR_DOMAIN_SYSTEM, 0, "Debug message");
    assert(error_callback_called_count == 1);
    assert(last_error_received.severity == ERROR_SEVERITY_DEBUG);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_SYSTEM, 0, "Info message");
    assert(error_callback_called_count == 1);
    assert(last_error_received.severity == ERROR_SEVERITY_INFO);
    
    error_callback_called_count = 0;
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, 0, "Warning message");
    assert(error_callback_called_count == 1);
    assert(last_error_received.severity == ERROR_SEVERITY_WARNING);
    
    error_callback_called_count = 0;
    ERROR_ERROR(ERROR_DOMAIN_SYSTEM, 0, "Error message");
    assert(error_callback_called_count == 1);
    assert(last_error_received.severity == ERROR_SEVERITY_ERROR);
    
    error_callback_called_count = 0;
    ERROR_CRITICAL(ERROR_DOMAIN_SYSTEM, ERROR_SYSTEM_INIT_FAILED,
                   "Critical message");
    assert(error_callback_called_count == 1);
    assert(last_error_received.severity == ERROR_SEVERITY_CRITICAL);
    assert(last_error_received.code == ERROR_SYSTEM_INIT_FAILED);
    
    printf("  ✓ Error severity levels test passed\n");
}

static void test_error_domains(void)
{
    printf("Testing error domains...\n");
    
    error_callback_called_count = 0;
    error_init();
    error_register_callback(test_error_callback);
    
    /* Test all defined domains */
    ERROR_INFO(ERROR_DOMAIN_SYSTEM, 0, "System domain");
    assert(last_error_received.domain == ERROR_DOMAIN_SYSTEM);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_HAL, 0, "HAL domain");
    assert(last_error_received.domain == ERROR_DOMAIN_HAL);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_DISPLAY, 0, "Display domain");
    assert(last_error_received.domain == ERROR_DOMAIN_DISPLAY);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_BLE, 0, "BLE domain");
    assert(last_error_received.domain == ERROR_DOMAIN_BLE);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_FLASH, 0, "Flash domain");
    assert(last_error_received.domain == ERROR_DOMAIN_FLASH);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_BATTERY, 0, "Battery domain");
    assert(last_error_received.domain == ERROR_DOMAIN_BATTERY);
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_APPLICATION, 0, "Application domain");
    assert(last_error_received.domain == ERROR_DOMAIN_APPLICATION);
    
    printf("  ✓ Error domains test passed\n");
}

static void test_error_edge_cases(void)
{
    printf("Testing error edge cases...\n");
    
    /* Test without initialization */
    error_clear_callbacks();
    mock_error_state.initialized = false;
    
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_SYSTEM, 0, "Should not trigger without init");
    
    /* Callback should not be called */
    assert(error_callback_called_count == 0);
    
    /* Re-initialize for further tests */
    error_init();
    error_register_callback(test_error_callback);
    
    /* Test empty message */
    error_callback_called_count = 0;
    ERROR_INFO(ERROR_DOMAIN_SYSTEM, 0, "");
    
    assert(error_callback_called_count == 1);
    assert(strlen(last_error_received.message) == 0);
    
    /* Test very long message (should be truncated) */
    error_callback_called_count = 0;
    char long_message[512];
    memset(long_message, 'A', 511);
    long_message[511] = '\0';
    
    ERROR_WARNING(ERROR_DOMAIN_SYSTEM, 0, "%s", long_message);
    
    assert(error_callback_called_count == 1);
    assert(strlen(last_error_received.message) <= ERROR_MAX_MESSAGE_LENGTH);
    
    printf("  ✓ Error edge cases test passed\n");
}

/* Test runner */
int main(void)
{
    printf("\n=== Running Error System Unit Tests ===\n\n");
    
    test_error_init();
    test_error_macros();
    test_error_callback_registration();
    test_error_multiple_callbacks();
    test_error_format_strings();
    test_error_severity_levels();
    test_error_domains();
    test_error_edge_cases();
    
    printf("\n=== All Error System tests passed ===\n\n");
    
    return 0;
}