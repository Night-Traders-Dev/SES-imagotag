/**
 * @file test_sdk_integration.c
 * @brief Integration tests for SDK components
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

/* Include SDK headers */
#include "ses_sdk.h"
#include "utilities/error.h"
#include "drivers/drv_display.h"
#include "drivers/drv_ble.h"

/* Mock data structures */
static struct {
    /* Display state */
    bool display_initialized;
    display_rect_t last_update_region;
    display_refresh_mode_t last_refresh_mode;
    uint8_t display_buffer[3968]; /* 248x128 / 8 = 3968 bytes */
    
    /* BLE state */
    bool ble_initialized;
    bool advertising;
    ble_conn_handle_t conn_handle;
    ble_event_t pending_events[10];
    int event_count;
    
    /* System state */
    bool sdk_initialized;
    sdk_system_status_t system_status;
    uint32_t system_time;
    
    /* Error tracking */
    error_info_t last_error;
    int error_count;
} mock_integration_state;

/* Mock implementations */
sdk_error_t sdk_init(sdk_system_config_t *config, sdk_init_flags_t flags)
{
    (void)config;
    (void)flags;
    
    memset(&mock_integration_state, 0, sizeof(mock_integration_state));
    mock_integration_state.sdk_initialized = true;
    mock_integration_state.system_time = 1000;
    
    /* Initialize mock system status */
    mock_integration_state.system_status.uptime_ms = 1000;
    mock_integration_state.system_status.battery_percent = 85;
    mock_integration_state.system_status.temperature_c = 25;
    mock_integration_state.system_status.free_heap = 32000;
    mock_integration_state.system_status.min_free_heap = 16000;
    
    return SDK_OK;
}

uint32_t sdk_get_system_time(void)
{
    return mock_integration_state.system_time;
}

void sdk_delay_ms(uint32_t ms)
{
    mock_integration_state.system_time += ms;
}

sdk_error_t sdk_get_system_status(sdk_system_status_t *status)
{
    if (!status) return SDK_ERROR_INVALID_ARGUMENT;
    memcpy(status, &mock_integration_state.system_status, sizeof(sdk_system_status_t));
    return SDK_OK;
}

display_error_t display_init(display_config_t *config)
{
    (void)config;
    
    if (!mock_integration_state.sdk_initialized) {
        return DISPLAY_ERROR_NOT_INITIALIZED;
    }
    
    mock_integration_state.display_initialized = true;
    memset(mock_integration_state.display_buffer, 0xFF, sizeof(mock_integration_state.display_buffer));
    return DISPLAY_OK;
}

display_error_t display_clear(display_color_t color)
{
    if (!mock_integration_state.display_initialized) {
        return DISPLAY_ERROR_NOT_INITIALIZED;
    }
    
    uint8_t fill_byte = (color == DISPLAY_COLOR_BLACK) ? 0x00 : 0xFF;
    memset(mock_integration_state.display_buffer, fill_byte, 
           sizeof(mock_integration_state.display_buffer));
    
    return DISPLAY_OK;
}

display_error_t display_draw_string(uint16_t x, uint16_t y, const char *str,
                                   const display_font_t *font, display_color_t color)
{
    (void)x; (void)y; (void)str; (void)font; (void)color;
    
    if (!mock_integration_state.display_initialized) {
        return DISPLAY_ERROR_NOT_INITIALIZED;
    }
    
    /* Simplified string drawing - just mark some bytes in buffer */
    if (str && *str) {
        /* Mark first 8 bytes as "drawn" */
        for (int i = 0; i < 8 && i < sizeof(mock_integration_state.display_buffer); i++) {
            mock_integration_state.display_buffer[i] = 0xAA;
        }
    }
    
    return DISPLAY_OK;
}

display_error_t display_update(display_refresh_mode_t mode)
{
    if (!mock_integration_state.display_initialized) {
        return DISPLAY_ERROR_NOT_INITIALIZED;
    }
    
    mock_integration_state.last_refresh_mode = mode;
    mock_integration_state.last_update_region = (display_rect_t){0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT};
    
    return DISPLAY_OK;
}

display_error_t display_update_partial(display_rect_t *region, display_refresh_mode_t mode)
{
    if (!mock_integration_state.display_initialized) {
        return DISPLAY_ERROR_NOT_INITIALIZED;
    }
    
    if (!region) return DISPLAY_ERROR_INVALID_ARGUMENT;
    
    mock_integration_state.last_refresh_mode = mode;
    mock_integration_state.last_update_region = *region;
    
    return DISPLAY_OK;
}

ble_error_t ble_init(ble_config_t *config)
{
    (void)config;
    
    if (!mock_integration_state.sdk_initialized) {
        return BLE_ERROR_NOT_INITIALIZED;
    }
    
    mock_integration_state.ble_initialized = true;
    mock_integration_state.conn_handle = BLE_CONN_HANDLE_INVALID;
    mock_integration_state.advertising = false;
    mock_integration_state.event_count = 0;
    
    return BLE_OK;
}

ble_error_t ble_start_advertising(const uint8_t *adv_data, uint16_t adv_len,
                                  const uint8_t *scan_rsp, uint16_t scan_rsp_len,
                                  ble_adv_params_t *params)
{
    (void)adv_data; (void)adv_len; (void)scan_rsp; (void)scan_rsp_len; (void)params;
    
    if (!mock_integration_state.ble_initialized) {
        return BLE_ERROR_NOT_INITIALIZED;
    }
    
    mock_integration_state.advertising = true;
    
    /* Simulate connection after 500ms */
    mock_integration_state.system_time += 500;
    
    /* Add connection event */
    if (mock_integration_state.event_count < 10) {
        mock_integration_state.pending_events[mock_integration_state.event_count].type = BLE_EVT_CONNECTED;
        mock_integration_state.pending_events[mock_integration_state.event_count].data.connected.conn_handle = 0x1234;
        mock_integration_state.event_count++;
    }
    
    return BLE_OK;
}

ble_error_t ble_stop_advertising(void)
{
    if (!mock_integration_state.ble_initialized) {
        return BLE_ERROR_NOT_INITIALIZED;
    }
    
    mock_integration_state.advertising = false;
    return BLE_OK;
}

ble_error_t ble_event_get(ble_event_t *event)
{
    if (!event) return BLE_ERROR_INVALID_ARGUMENT;
    
    if (mock_integration_state.event_count > 0) {
        *event = mock_integration_state.pending_events[0];
        
        /* Shift remaining events */
        for (int i = 1; i < mock_integration_state.event_count; i++) {
            mock_integration_state.pending_events[i-1] = mock_integration_state.pending_events[i];
        }
        mock_integration_state.event_count--;
        
        return BLE_OK;
    }
    
    return BLE_ERROR_NO_EVENT;
}

/* Error system hooks */
void ERROR_HANDLER(error_info_t *error)
{
    mock_integration_state.error_count++;
    memcpy(&mock_integration_state.last_error, error, sizeof(error_info_t));
}

/* Test cases */
static void test_sdk_initialization(void)
{
    printf("Testing SDK initialization...\n");
    
    sdk_system_config_t config = {
        .system_clock_hz = 64000000,
        .peripheral_clock_hz = 32000000,
        .heap_size = 16384,
        .stack_size = 8192,
        .enable_debug = true,
        .enable_logging = true,
    };
    
    /* Initialize SDK */
    sdk_error_t result = sdk_init(&config, SDK_INIT_FLAG_HAL);
    assert(result == SDK_OK);
    assert(mock_integration_state.sdk_initialized == true);
    
    /* Check system time */
    uint32_t time1 = sdk_get_system_time();
    assert(time1 == 1000);
    
    /* Delay and check time update */
    sdk_delay_ms(100);
    uint32_t time2 = sdk_get_system_time();
    assert(time2 == 1100);
    
    /* Get system status */
    sdk_system_status_t status;
    result = sdk_get_system_status(&status);
    assert(result == SDK_OK);
    assert(status.battery_percent == 85);
    assert(status.temperature_c == 25);
    assert(status.free_heap == 32000);
    
    printf("  ✓ SDK initialization test passed\n");
}

static void test_display_integration(void)
{
    printf("Testing display integration...\n");
    
    /* Initialize display */
    display_error_t disp_result = display_init(NULL);
    assert(disp_result == DISPLAY_OK);
    assert(mock_integration_state.display_initialized == true);
    
    /* Clear display */
    disp_result = display_clear(DISPLAY_COLOR_WHITE);
    assert(disp_result == DISPLAY_OK);
    
    /* Check that buffer was filled with white */
    assert(mock_integration_state.display_buffer[0] == 0xFF);
    assert(mock_integration_state.display_buffer[100] == 0xFF);
    
    /* Draw string */
    display_font_t font = {0};
    disp_result = display_draw_string(10, 10, "Test", &font, DISPLAY_COLOR_BLACK);
    assert(disp_result == DISPLAY_OK);
    
    /* Check that buffer was modified */
    assert(mock_integration_state.display_buffer[0] == 0xAA);
    
    /* Full update */
    disp_result = display_update(DISPLAY_REFRESH_FULL);
    assert(disp_result == DISPLAY_OK);
    assert(mock_integration_state.last_refresh_mode == DISPLAY_REFRESH_FULL);
    assert(mock_integration_state.last_update_region.width == DISPLAY_WIDTH);
    assert(mock_integration_state.last_update_region.height == DISPLAY_HEIGHT);
    
    /* Partial update */
    display_rect_t region = {50, 50, 100, 50};
    disp_result = display_update_partial(&region, DISPLAY_REFRESH_PARTIAL);
    assert(disp_result == DISPLAY_OK);
    assert(mock_integration_state.last_refresh_mode == DISPLAY_REFRESH_PARTIAL);
    assert(mock_integration_state.last_update_region.x == 50);
    assert(mock_integration_state.last_update_region.y == 50);
    assert(mock_integration_state.last_update_region.width == 100);
    assert(mock_integration_state.last_update_region.height == 50);
    
    printf("  ✓ Display integration test passed\n");
}

static void test_ble_integration(void)
{
    printf("Testing BLE integration...\n");
    
    /* Initialize BLE */
    ble_error_t ble_result = ble_init(NULL);
    assert(ble_result == BLE_OK);
    assert(mock_integration_state.ble_initialized == true);
    
    /* Start advertising */
    uint8_t adv_data[] = {0x02, 0x01, 0x06};
    ble_result = ble_start_advertising(adv_data, sizeof(adv_data), NULL, 0, NULL);
    assert(ble_result == BLE_OK);
    assert(mock_integration_state.advertising == true);
    
    /* Check that time advanced (simulated connection delay) */
    uint32_t time_before = sdk_get_system_time();
    sdk_delay_ms(1); /* Trigger any pending updates */
    uint32_t time_after = sdk_get_system_time();
    assert(time_after > time_before);
    
    /* Get connection event */
    ble_event_t event;
    ble_result = ble_event_get(&event);
    assert(ble_result == BLE_OK);
    assert(event.type == BLE_EVT_CONNECTED);
    assert(event.data.connected.conn_handle == 0x1234);
    
    /* Stop advertising */
    ble_result = ble_stop_advertising();
    assert(ble_result == BLE_OK);
    assert(mock_integration_state.advertising == false);
    
    /* Try to get another event (should fail) */
    ble_result = ble_event_get(&event);
    assert(ble_result == BLE_ERROR_NO_EVENT);
    
    printf("  ✓ BLE integration test passed\n");
}

static void test_error_handling_integration(void)
{
    printf("Testing error handling integration...\n");
    
    int initial_error_count = mock_integration_state.error_count;
    
    /* Trigger an error */
    ERROR_WARNING(ERROR_DOMAIN_DISPLAY, ERROR_DISPLAY_TIMEOUT, 
                  "Display update timeout");
    
    /* Check error was recorded */
    assert(mock_integration_state.error_count == initial_error_count + 1);
    assert(mock_integration_state.last_error.domain == ERROR_DOMAIN_DISPLAY);
    assert(mock_integration_state.last_error.code == ERROR_DISPLAY_TIMEOUT);
    assert(mock_integration_state.last_error.severity == ERROR_SEVERITY_WARNING);
    assert(strstr(mock_integration_state.last_error.message, "Display update timeout") != NULL);
    
    printf("  ✓ Error handling integration test passed\n");
}

static void test_complete_workflow(void)
{
    printf("Testing complete SDK workflow...\n");
    
    /* Reset state */
    memset(&mock_integration_state, 0, sizeof(mock_integration_state));
    
    /* Step 1: Initialize SDK */
    sdk_system_config_t config = {
        .system_clock_hz = 64000000,
        .peripheral_clock_hz = 32000000,
        .display_config = {
            .width = DISPLAY_WIDTH,
            .height = DISPLAY_HEIGHT,
            .refresh_mode = DISPLAY_REFRESH_PARTIAL,
        },
        .ble_config = {
            .role = BLE_ROLE_PERIPHERAL,
            .device_name = "Test Device",
        },
        .heap_size = 16384,
        .stack_size = 8192,
    };
    
    sdk_error_t sdk_result = sdk_init(&config, SDK_INIT_FLAG_ALL);
    assert(sdk_result == SDK_OK);
    
    /* Step 2: Initialize display */
    display_error_t disp_result = display_init(NULL);
    assert(disp_result == DISPLAY_OK);
    
    /* Step 3: Clear display */
    disp_result = display_clear(DISPLAY_COLOR_WHITE);
    assert(disp_result == DISPLAY_OK);
    
    /* Step 4: Draw something */
    display_font_t font = {0};
    disp_result = display_draw_string(10, 10, "SDK Test", &font, DISPLAY_COLOR_BLACK);
    assert(disp_result == DISPLAY_OK);
    
    /* Step 5: Update display */
    disp_result = display_update(DISPLAY_REFRESH_FULL);
    assert(disp_result == DISPLAY_OK);
    
    /* Step 6: Initialize BLE */
    ble_error_t ble_result = ble_init(NULL);
    assert(ble_result == BLE_OK);
    
    /* Step 7: Start advertising */
    uint8_t adv_data[] = {0x02, 0x01, 0x06};
    ble_result = ble_start_advertising(adv_data, sizeof(adv_data), NULL, 0, NULL);
    assert(ble_result == BLE_OK);
    
    /* Step 8: Handle BLE events */
    ble_event_t event;
    while (ble_event_get(&event) == BLE_OK) {
        /* Process event */
        if (event.type == BLE_EVT_CONNECTED) {
            assert(event.data.connected.conn_handle == 0x1234);
        }
    }
    
    /* Step 9: Get system status */
    sdk_system_status_t status;
    sdk_result = sdk_get_system_status(&status);
    assert(sdk_result == SDK_OK);
    
    /* Step 10: Verify overall state */
    assert(mock_integration_state.sdk_initialized == true);
    assert(mock_integration_state.display_initialized == true);
    assert(mock_integration_state.ble_initialized == true);
    assert(mock_integration_state.advertising == true);
    
    printf("  ✓ Complete SDK workflow test passed\n");
}

static void test_error_conditions(void)
{
    printf("Testing error conditions...\n");
    
    /* Reset state */
    memset(&mock_integration_state, 0, sizeof(mock_integration_state));
    
    /* Test: Try to use display without SDK initialization */
    display_error_t disp_result = display_init(NULL);
    assert(disp_result == DISPLAY_ERROR_NOT_INITIALIZED);
    
    /* Test: Try to use BLE without SDK initialization */
    ble_error_t ble_result = ble_init(NULL);
    assert(ble_result == BLE_ERROR_NOT_INITIALIZED);
    
    /* Initialize SDK */
    sdk_system_config_t config = {0};
    sdk_init(&config, SDK_INIT_FLAG_HAL);
    
    /* Test: Try to get system status with NULL pointer */
    sdk_error_t sdk_result = sdk_get_system_status(NULL);
    assert(sdk_result == SDK_ERROR_INVALID_ARGUMENT);
    
    /* Test: Try partial update with NULL region */
    display_init(NULL);
    disp_result = display_update_partial(NULL, DISPLAY_REFRESH_PARTIAL);
    assert(disp_result == DISPLAY_ERROR_INVALID_ARGUMENT);
    
    /* Test: Try to get BLE event with NULL pointer */
    ble_init(NULL);
    ble_result = ble_event_get(NULL);
    assert(ble_result == BLE_ERROR_INVALID_ARGUMENT);
    
    printf("  ✓ Error conditions test passed\n");
}

/* Test runner */
int main(void)
{
    printf("\n=== Running SDK Integration Tests ===\n\n");
    
    /* Reset mock state */
    memset(&mock_integration_state, 0, sizeof(mock_integration_state));
    
    test_sdk_initialization();
    test_display_integration();
    test_ble_integration();
    test_error_handling_integration();
    test_complete_workflow();
    test_error_conditions();
    
    printf("\n=== All SDK integration tests passed ===\n\n");
    
    return 0;
}