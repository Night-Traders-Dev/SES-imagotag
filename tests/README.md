# SES-imagotag Tests

This directory contains unit and integration tests for the SES-imagotag E300 firmware and SDK.

## Test Structure

```
tests/
├── unit/                     # Unit tests
│   ├── test_hal_gpio.c      # HAL GPIO unit tests
│   ├── test_error_system.c  # Error system unit tests
│   └── test_display.c       # Display driver unit tests
├── integration/              # Integration tests
│   ├── test_sdk_integration.c # SDK integration tests
│   └── test_complete_app.c    # Complete application tests
├── mocks/                   # Mock implementations
│   ├── mock_hal.c          # HAL mock implementations
│   └── mock_drivers.c      # Driver mock implementations
├── fixtures/               # Test fixtures and data
│   ├── test_images/        # Test images for display tests
│   └── test_configs/       # Test configuration files
├── CMakeLists.txt          # CMake configuration
├── run_tests.sh           # Test runner script
└── README.md              # This file
```

## Running Tests

### Using CMake (Recommended)

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build tests
make

# Run all tests
make run-all-tests

# Or run tests with ctest
ctest --output-on-failure
```

### Using the Shell Script

```bash
# Make the script executable
chmod +x run_tests.sh

# Run all tests
./run_tests.sh
```

### Running Individual Tests

```bash
# Build and run specific test
gcc -I../sdk/include -std=c99 -Wall -g -o test_unit tests/unit/test_hal_gpio.c
./test_unit
```

## Writing Tests

### Unit Tests

Unit tests focus on testing individual components in isolation. Use mocks for dependencies.

Example unit test structure:

```c
#include <assert.h>
#include "hal/hal_gpio.h"

/* Mock implementations */
static int mock_gpio_state = 0;

int hal_gpio_write(gpio_pin_t pin, gpio_pin_state_t state) {
    mock_gpio_state = state;
    return GPIO_OK;
}

/* Test cases */
static void test_gpio_write(void) {
    int result = hal_gpio_write(0, GPIO_STATE_HIGH);
    assert(result == GPIO_OK);
    assert(mock_gpio_state == GPIO_STATE_HIGH);
}

int main(void) {
    test_gpio_write();
    printf("All tests passed!\n");
    return 0;
}
```

### Integration Tests

Integration tests verify that multiple components work together correctly.

Example integration test structure:

```c
#include <assert.h>
#include "ses_sdk.h"
#include "drivers/drv_display.h"

static void test_sdk_display_integration(void) {
    /* Initialize SDK */
    sdk_system_config_t config = {0};
    sdk_error_t sdk_result = sdk_init(&config, SDK_INIT_FLAG_HAL);
    assert(sdk_result == SDK_OK);
    
    /* Initialize display */
    display_error_t disp_result = display_init(NULL);
    assert(disp_result == DISPLAY_OK);
    
    /* Clear display */
    disp_result = display_clear(DISPLAY_COLOR_WHITE);
    assert(disp_result == DISPLAY_OK);
    
    /* Test complete */
    printf("Integration test passed\n");
}
```

## Mock Implementations

Mocks are used to simulate hardware and external dependencies. They should be placed in the `mocks/` directory.

### Creating Mocks

1. Create a header file with function declarations:
```c
// mocks/mock_display.h
#ifndef MOCK_DISPLAY_H
#define MOCK_DISPLAY_H

#include "drivers/drv_display.h"

/* Mock state structure */
typedef struct {
    bool initialized;
    uint8_t buffer[3968];
    display_rect_t last_update;
} mock_display_state_t;

/* Mock implementations */
display_error_t mock_display_init(display_config_t *config);
display_error_t mock_display_clear(display_color_t color);

/* Test helpers */
void mock_display_reset(void);
mock_display_state_t *mock_display_get_state(void);

#endif // MOCK_DISPLAY_H
```

2. Implement the mock functions:
```c
// mocks/mock_display.c
#include "mock_display.h"

static mock_display_state_t mock_state = {0};

display_error_t mock_display_init(display_config_t *config) {
    (void)config;
    mock_state.initialized = true;
    return DISPLAY_OK;
}

void mock_display_reset(void) {
    memset(&mock_state, 0, sizeof(mock_state));
}
```

## Test Fixtures

Test fixtures provide data and setup/teardown functions for tests.

Example fixture:

```c
// fixtures/display_fixture.c
#include "display_fixture.h"

display_config_t *create_display_config(void) {
    static display_config_t config = {
        .width = DISPLAY_WIDTH,
        .height = DISPLAY_HEIGHT,
        .rotation = DISPLAY_ROTATION_0,
        .refresh_mode = DISPLAY_REFRESH_FULL,
        .spi_speed_hz = 2000000,
        .spi_mode = 0,
        .use_hardware_reset = true,
        .use_busy_pin = true,
    };
    return &config;
}

void reset_display_state(void) {
    /* Reset any global display state */
}
```

## Best Practices

1. **Test Isolation**: Each test should be independent and not rely on state from other tests.

2. **Clear Test Names**: Use descriptive names like `test_gpio_write_high_sets_pin_state`.

3. **Assert Early**: Check conditions as soon as possible in tests.

4. **Mock Dependencies**: Use mocks for hardware and external systems.

5. **Test Edge Cases**: Include tests for error conditions and boundary values.

6. **Keep Tests Fast**: Tests should run quickly to enable frequent testing.

7. **Document Test Purpose**: Use comments to explain what each test verifies.

## Continuous Integration

Tests can be integrated into the CI/CD pipeline. The `CMakeLists.txt` includes targets for running tests with `ctest`.

Example GitHub Actions configuration:

```yaml
name: Tests
on: [push, pull_request]

jobs:
  test:
    runs-on: ubuntu-latest
    steps:
    - uses: actions/checkout@v2
    - name: Install dependencies
      run: sudo apt-get install -y gcc-arm-none-eabi
    - name: Configure
      run: cmake -B build .
    - name: Build
      run: cmake --build build
    - name: Test
      run: cd build && ctest --output-on-failure
```

## Troubleshooting

### Common Issues

1. **Missing Headers**: Ensure include paths are set correctly in `CMakeLists.txt` or compiler flags.

2. **Linker Errors**: Check that all required mock implementations are linked.

3. **Test Failures**: Run tests with `--output-on-failure` to see detailed output.

4. **Memory Issues**: Use tools like Valgrind for memory leak detection:
   ```bash
   valgrind --leak-check=full ./test_program
   ```

### Debugging Tests

Use `gdb` for debugging test failures:

```bash
gcc -g -o test_program test_file.c
gdb ./test_program
(gdb) break test_function
(gdb) run
```

## Coverage Reports

To generate code coverage reports:

```bash
# Configure with coverage enabled
cmake -DENABLE_COVERAGE=ON ..

# Build and run tests
make
make run-all-tests

# Generate coverage report (requires lcov)
lcov --capture --directory . --output-file coverage.info
genhtml coverage.info --output-directory coverage_report
```

## Adding New Tests

1. Create test file in appropriate directory (`unit/` or `integration/`)
2. Add to `CMakeLists.txt` with `add_executable` and `add_test`
3. Update `run_tests.sh` if using shell script
4. Run tests to verify they work
5. Update documentation if needed