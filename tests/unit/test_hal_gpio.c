/**
 * @file test_hal_gpio.c
 * @brief Unit tests for HAL GPIO module
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>

/* Include the actual header for type definitions */
#include "hal/hal_gpio.h"

/* Mock implementation for testing */
static struct {
    gpio_pin_state_t pin_states[64];
    bool pin_directions[64];
    bool interrupts_enabled[64];
    gpio_interrupt_callback_t callbacks[64];
    void *callback_args[64];
} mock_gpio_state;

/* Test helper functions */
static void reset_mock_state(void)
{
    memset(&mock_gpio_state, 0, sizeof(mock_gpio_state));
    for (int i = 0; i < 64; i++) {
        mock_gpio_state.pin_states[i] = GPIO_STATE_LOW;
    }
}

/* Mock implementations */
int hal_gpio_init_system(void)
{
    reset_mock_state();
    return GPIO_OK;
}

int hal_gpio_configure(gpio_pin_t pin, gpio_config_t *config)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    if (!config) return GPIO_ERROR_INVALID_ARGUMENT;
    
    mock_gpio_state.pin_directions[pin] = 
        (config->direction == GPIO_DIRECTION_OUTPUT);
    
    return GPIO_OK;
}

int hal_gpio_write(gpio_pin_t pin, gpio_pin_state_t state)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    if (state != GPIO_STATE_LOW && state != GPIO_STATE_HIGH) 
        return GPIO_ERROR_INVALID_ARGUMENT;
    
    mock_gpio_state.pin_states[pin] = state;
    return GPIO_OK;
}

gpio_pin_state_t hal_gpio_read(gpio_pin_t pin)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    return mock_gpio_state.pin_states[pin];
}

int hal_gpio_toggle(gpio_pin_t pin)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    
    if (mock_gpio_state.pin_states[pin] == GPIO_STATE_LOW) {
        mock_gpio_state.pin_states[pin] = GPIO_STATE_HIGH;
    } else {
        mock_gpio_state.pin_states[pin] = GPIO_STATE_LOW;
    }
    
    return GPIO_OK;
}

int hal_gpio_set_interrupt(gpio_pin_t pin, gpio_interrupt_mode_t mode, 
                           gpio_interrupt_callback_t callback, void *arg)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    if (!callback) return GPIO_ERROR_INVALID_ARGUMENT;
    
    mock_gpio_state.interrupts_enabled[pin] = true;
    mock_gpio_state.callbacks[pin] = callback;
    mock_gpio_state.callback_args[pin] = arg;
    
    return GPIO_OK;
}

int hal_gpio_clear_interrupt(gpio_pin_t pin)
{
    if (pin >= 64) return GPIO_ERROR_INVALID_PIN;
    
    mock_gpio_state.interrupts_enabled[pin] = false;
    mock_gpio_state.callbacks[pin] = NULL;
    mock_gpio_state.callback_args[pin] = NULL;
    
    return GPIO_OK;
}

/* Test cases */
static void test_gpio_init_system(void)
{
    printf("Testing hal_gpio_init_system...\n");
    
    int result = hal_gpio_init_system();
    assert(result == GPIO_OK);
    
    /* Verify mock state was reset */
    for (int i = 0; i < 64; i++) {
        assert(mock_gpio_state.pin_states[i] == GPIO_STATE_LOW);
        assert(mock_gpio_state.pin_directions[i] == false);
        assert(mock_gpio_state.interrupts_enabled[i] == false);
        assert(mock_gpio_state.callbacks[i] == NULL);
    }
    
    printf("  ✓ hal_gpio_init_system test passed\n");
}

static void test_gpio_configure(void)
{
    printf("Testing hal_gpio_configure...\n");
    
    gpio_config_t config = {
        .direction = GPIO_DIRECTION_OUTPUT,
        .pull = GPIO_PULL_NONE,
        .drive_strength = GPIO_DRIVE_STRENGTH_MEDIUM
    };
    
    /* Test valid configuration */
    int result = hal_gpio_configure(0, &config);
    assert(result == GPIO_OK);
    assert(mock_gpio_state.pin_directions[0] == true);
    
    /* Test invalid pin */
    result = hal_gpio_configure(100, &config);
    assert(result == GPIO_ERROR_INVALID_PIN);
    
    /* Test NULL config */
    result = hal_gpio_configure(0, NULL);
    assert(result == GPIO_ERROR_INVALID_ARGUMENT);
    
    printf("  ✓ hal_gpio_configure test passed\n");
}

static void test_gpio_write_read(void)
{
    printf("Testing hal_gpio_write and hal_gpio_read...\n");
    
    /* Test writing high */
    int result = hal_gpio_write(1, GPIO_STATE_HIGH);
    assert(result == GPIO_OK);
    assert(hal_gpio_read(1) == GPIO_STATE_HIGH);
    
    /* Test writing low */
    result = hal_gpio_write(1, GPIO_STATE_LOW);
    assert(result == GPIO_OK);
    assert(hal_gpio_read(1) == GPIO_STATE_LOW);
    
    /* Test invalid pin */
    result = hal_gpio_write(100, GPIO_STATE_HIGH);
    assert(result == GPIO_ERROR_INVALID_PIN);
    assert(hal_gpio_read(100) == GPIO_ERROR_INVALID_PIN);
    
    /* Test invalid state */
    result = hal_gpio_write(1, 255); /* Invalid state */
    assert(result == GPIO_ERROR_INVALID_ARGUMENT);
    
    printf("  ✓ hal_gpio_write/read test passed\n");
}

static void test_gpio_toggle(void)
{
    printf("Testing hal_gpio_toggle...\n");
    
    /* Start with low */
    hal_gpio_write(2, GPIO_STATE_LOW);
    assert(hal_gpio_read(2) == GPIO_STATE_LOW);
    
    /* Toggle to high */
    int result = hal_gpio_toggle(2);
    assert(result == GPIO_OK);
    assert(hal_gpio_read(2) == GPIO_STATE_HIGH);
    
    /* Toggle back to low */
    result = hal_gpio_toggle(2);
    assert(result == GPIO_OK);
    assert(hal_gpio_read(2) == GPIO_STATE_LOW);
    
    /* Test invalid pin */
    result = hal_gpio_toggle(100);
    assert(result == GPIO_ERROR_INVALID_PIN);
    
    printf("  ✓ hal_gpio_toggle test passed\n");
}

/* Test callback for interrupt testing */
static bool test_callback_called = false;
static void *test_callback_arg = NULL;

static void test_interrupt_callback(void *arg)
{
    test_callback_called = true;
    test_callback_arg = arg;
}

static void test_gpio_interrupts(void)
{
    printf("Testing hal_gpio_set_interrupt and hal_gpio_clear_interrupt...\n");
    
    test_callback_called = false;
    test_callback_arg = NULL;
    void *test_arg = (void *)0x12345678;
    
    /* Test setting interrupt */
    int result = hal_gpio_set_interrupt(3, GPIO_INTERRUPT_RISING_EDGE, 
                                       test_interrupt_callback, test_arg);
    assert(result == GPIO_OK);
    assert(mock_gpio_state.interrupts_enabled[3] == true);
    assert(mock_gpio_state.callbacks[3] == test_interrupt_callback);
    assert(mock_gpio_state.callback_args[3] == test_arg);
    
    /* Test clearing interrupt */
    result = hal_gpio_clear_interrupt(3);
    assert(result == GPIO_OK);
    assert(mock_gpio_state.interrupts_enabled[3] == false);
    assert(mock_gpio_state.callbacks[3] == NULL);
    assert(mock_gpio_state.callback_args[3] == NULL);
    
    /* Test invalid pin */
    result = hal_gpio_set_interrupt(100, GPIO_INTERRUPT_RISING_EDGE, 
                                   test_interrupt_callback, NULL);
    assert(result == GPIO_ERROR_INVALID_PIN);
    
    result = hal_gpio_clear_interrupt(100);
    assert(result == GPIO_ERROR_INVALID_PIN);
    
    /* Test NULL callback */
    result = hal_gpio_set_interrupt(4, GPIO_INTERRUPT_RISING_EDGE, NULL, NULL);
    assert(result == GPIO_ERROR_INVALID_ARGUMENT);
    
    printf("  ✓ GPIO interrupt test passed\n");
}

static void test_gpio_edge_cases(void)
{
    printf("Testing GPIO edge cases...\n");
    
    /* Test multiple pin configurations */
    gpio_config_t output_config = {
        .direction = GPIO_DIRECTION_OUTPUT,
        .pull = GPIO_PULL_NONE,
        .drive_strength = GPIO_DRIVE_STRENGTH_MEDIUM
    };
    
    gpio_config_t input_config = {
        .direction = GPIO_DIRECTION_INPUT,
        .pull = GPIO_PULL_UP,
        .drive_strength = GPIO_DRIVE_STRENGTH_LOW
    };
    
    /* Configure multiple pins */
    for (int i = 0; i < 10; i++) {
        gpio_config_t config = (i % 2 == 0) ? output_config : input_config;
        int result = hal_gpio_configure(i, &config);
        assert(result == GPIO_OK);
        
        if (i % 2 == 0) {
            assert(mock_gpio_state.pin_directions[i] == true); /* Output */
        } else {
            assert(mock_gpio_state.pin_directions[i] == false); /* Input */
        }
    }
    
    /* Verify each pin can be read independently */
    for (int i = 0; i < 10; i++) {
        gpio_pin_state_t state = hal_gpio_read(i);
        assert(state == GPIO_STATE_LOW); /* Should be low after init */
    }
    
    printf("  ✓ GPIO edge cases test passed\n");
}

/* Test runner */
int main(void)
{
    printf("\n=== Running HAL GPIO Unit Tests ===\n\n");
    
    reset_mock_state();
    
    test_gpio_init_system();
    test_gpio_configure();
    test_gpio_write_read();
    test_gpio_toggle();
    test_gpio_interrupts();
    test_gpio_edge_cases();
    
    printf("\n=== All HAL GPIO tests passed ===\n\n");
    
    return 0;
}