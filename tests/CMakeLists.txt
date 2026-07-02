# CMake configuration for SES-imagotag tests
cmake_minimum_required(VERSION 3.10)
project(ses_imagotag_tests C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror -g -O0")

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/sdk/include
    ${CMAKE_SOURCE_DIR}/sdk/include/hal
    ${CMAKE_SOURCE_DIR}/sdk/include/drivers
    ${CMAKE_SOURCE_DIR}/sdk/include/utilities
    ${CMAKE_SOURCE_DIR}/sdk/include/middleware
)

# Unit tests
add_executable(test_hal_gpio unit/test_hal_gpio.c)
add_executable(test_error_system unit/test_error_system.c)

# Integration tests
add_executable(test_sdk_integration integration/test_sdk_integration.c)

# Mock implementations (if needed)
# add_library(test_mocks STATIC mocks/mock_hal.c mocks/mock_drivers.c)

# Add test targets
enable_testing()

# Unit tests
add_test(NAME test_hal_gpio COMMAND test_hal_gpio)
add_test(NAME test_error_system COMMAND test_error_system)
add_test(NAME test_sdk_integration COMMAND test_sdk_integration)

# Test properties
set_tests_properties(test_hal_gpio PROPERTIES TIMEOUT 30)
set_tests_properties(test_error_system PROPERTIES TIMEOUT 30)
set_tests_properties(test_sdk_integration PROPERTIES TIMEOUT 30)

# Custom target to run all tests
add_custom_target(run-all-tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    DEPENDS test_hal_gpio test_error_system test_sdk_integration
    COMMENT "Running all tests"
)

# Custom target to build and run tests
add_custom_target(check
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target run-all-tests
    COMMENT "Building and running all tests"
)

# Coverage support (if available)
option(ENABLE_COVERAGE "Enable code coverage" OFF)
if(ENABLE_COVERAGE)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} --coverage")
endif()

# Install test binaries (optional)
install(TARGETS test_hal_gpio test_error_system test_sdk_integration
    DESTINATION ${CMAKE_INSTALL_PREFIX}/tests
)