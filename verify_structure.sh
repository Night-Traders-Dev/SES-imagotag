#!/bin/bash
# Verification script for SES-imagotag repository structure

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Print with color
print_color() {
    echo -e "${1}${2}${NC}"
}

# Print section header
print_header() {
    echo ""
    print_color $BLUE "=== $1 ==="
    echo ""
}

# Check if file/directory exists
check_exists() {
    if [ -e "$1" ]; then
        print_color $GREEN "✓ $2"
        return 0
    else
        print_color $RED "✗ $2 (missing: $1)"
        return 1
    fi
}

# Check file content
check_file_content() {
    if [ -f "$1" ] && grep -q "$2" "$1"; then
        print_color $GREEN "✓ $3"
        return 0
    else
        print_color $RED "✗ $3 (pattern '$2' not found in $1)"
        return 1
    fi
}

# Initialize counters
TOTAL_CHECKS=0
PASSED_CHECKS=0

# Run check and update counters
run_check() {
    TOTAL_CHECKS=$((TOTAL_CHECKS + 1))
    if "$@"; then
        PASSED_CHECKS=$((PASSED_CHECKS + 1))
    fi
}

print_header "SES-imagotag Repository Structure Verification"
echo "Verifying repository structure at: $(pwd)"
echo "Date: $(date)"
echo ""

# Check root files
print_header "Root Directory Files"
run_check check_exists "README.md" "README documentation"
run_check check_exists "LICENSE" "License file"
run_check check_exists "CHANGELOG.md" "Changelog"
run_check check_exists "ROADMAP.md" "Roadmap"
run_check check_exists "requirements.txt" "Python requirements"
run_check check_exists "pyproject.toml" "Python project config"
run_check check_exists "CMakeLists.txt" "CMake build system"
run_check check_exists "Makefile" "Make wrapper"

# Check README content
run_check check_file_content "README.md" "SES-imagotag E300" "README has project title"
run_check check_file_content "README.md" "Night-Traders-Dev" "README has correct GitHub org"
run_check check_file_content "README.md" "Qualcomm QCC710" "README mentions hardware"

# Check documentation directory
print_header "Documentation Structure"
run_check check_exists "docs/" "Documentation directory"
run_check check_exists "docs/architecture.md" "Architecture documentation"
run_check check_exists "docs/hardware.md" "Hardware documentation"
run_check check_exists "docs/display.md" "Display documentation"
run_check check_exists "docs/ble.md" "BLE documentation"
run_check check_exists "docs/flashing.md" "Flashing documentation"
run_check check_exists "docs/reverse_engineering.md" "Reverse engineering docs"
run_check check_exists "docs/memory.md" "Memory map"
run_check check_exists "docs/sdk_notes.md" "SDK notes"
run_check check_exists "docs/recovery.md" "Recovery documentation"

# Check SDK directory
print_header "SDK Structure"
run_check check_exists "sdk/" "SDK directory"
run_check check_exists "sdk/include/" "SDK headers"
run_check check_exists "sdk/include/ses_sdk.h" "Main SDK header"
run_check check_exists "sdk/include/hal/" "HAL headers"
run_check check_exists "sdk/include/hal/hal_gpio.h" "GPIO HAL"
run_check check_exists "sdk/include/hal/hal_spi.h" "SPI HAL"
run_check check_exists "sdk/include/hal/hal_timer.h" "Timer HAL"
run_check check_exists "sdk/include/hal/hal_rtc.h" "RTC HAL"
run_check check_exists "sdk/include/hal/hal_power.h" "Power HAL"
run_check check_exists "sdk/include/drivers/" "Driver headers"
run_check check_exists "sdk/include/drivers/drv_display.h" "Display driver"
run_check check_exists "sdk/include/drivers/drv_ble.h" "BLE driver"
run_check check_exists "sdk/include/drivers/drv_flash.h" "Flash driver"
run_check check_exists "sdk/include/drivers/drv_battery.h" "Battery driver"
run_check check_exists "sdk/include/utilities/" "Utilities"
run_check check_exists "sdk/include/utilities/error.h" "Error handling"

# Check firmware directory
print_header "Firmware Structure"
run_check check_exists "firmware/" "Firmware directory"
run_check check_exists "firmware/boot/" "Bootloader"
run_check check_exists "firmware/boot/bootloader.c" "Bootloader source"
run_check check_exists "firmware/kernel/" "Kernel"
run_check check_exists "firmware/kernel/kernel.h" "Kernel header"
run_check check_exists "firmware/startup.s" "Startup assembly"
run_check check_exists "firmware/linker.ld" "Linker script"
run_check check_exists "firmware/app/" "Applications"
run_check check_exists "firmware/app/hello_world/" "Hello World example"
run_check check_exists "firmware/app/hello_world/main.c" "Hello World source"
run_check check_exists "firmware/app/image_viewer/" "Image Viewer example"
run_check check_exists "firmware/app/image_viewer/main.c" "Image Viewer source"
run_check check_exists "firmware/app/diagnostics/" "Diagnostics example"
run_check check_exists "firmware/app/diagnostics/main.c" "Diagnostics source"
run_check check_exists "firmware/app/sensor_monitor/" "Sensor Monitor example"
run_check check_exists "firmware/app/sensor_monitor/main.c" "Sensor Monitor source"

# Check tools directory
print_header "Tools Structure"
run_check check_exists "tools/" "Tools directory"
run_check check_exists "tools/ble_scanner.py" "BLE scanner tool"
run_check check_exists "tools/image_converter.py" "Image converter"
run_check check_exists "tools/ble_console.py" "BLE console"

# Check tests directory
print_header "Tests Structure"
run_check check_exists "tests/" "Tests directory"
run_check check_exists "tests/unit/" "Unit tests"
run_check check_exists "tests/unit/test_hal_gpio.c" "GPIO unit tests"
run_check check_exists "tests/unit/test_error_system.c" "Error system unit tests"
run_check check_exists "tests/integration/" "Integration tests"
run_check check_exists "tests/integration/test_sdk_integration.c" "SDK integration tests"
run_check check_exists "tests/run_tests.sh" "Test runner script"
run_check check_exists "tests/CMakeLists.txt" "Tests CMake config"
run_check check_exists "tests/README.md" "Tests documentation"

# Check toolchain
print_header "Toolchain"
run_check check_exists "toolchain/" "Toolchain directory"
run_check check_exists "toolchain/arm-none-eabi.cmake" "ARM toolchain config"

# Check Python virtual environment (optional)
print_header "Python Environment"
if [ -d "venv" ]; then
    print_color $GREEN "✓ Virtual environment exists"
    TOTAL_CHECKS=$((TOTAL_CHECKS + 1))
    PASSED_CHECKS=$((PASSED_CHECKS + 1))
else
    print_color $YELLOW "⚠ Virtual environment not found (run: python -m venv venv)"
fi

# Check if requirements can be installed
if command -v pip &> /dev/null; then
    print_color $GREEN "✓ pip is available"
    TOTAL_CHECKS=$((TOTAL_CHECKS + 1))
    PASSED_CHECKS=$((PASSED_CHECKS + 1))
else
    print_color $YELLOW "⚠ pip not found (Python tools may not work)"
fi

# Try to run a simple build test
print_header "Build Test"
if command -v cmake &> /dev/null && command -v make &> /dev/null; then
    echo "Attempting basic CMake configuration..."
    mkdir -p build_test && cd build_test
    if cmake .. > /dev/null 2>&1; then
        print_color $GREEN "✓ CMake configuration successful"
        TOTAL_CHECKS=$((TOTAL_CHECKS + 1))
        PASSED_CHECKS=$((PASSED_CHECKS + 1))
    else
        print_color $YELLOW "⚠ CMake configuration failed (may need toolchain)"
    fi
    cd ..
    rm -rf build_test
else
    print_color $YELLOW "⚠ CMake/make not available (build system check skipped)"
fi

# Summary
print_header "Verification Summary"
echo "Total checks: $TOTAL_CHECKS"
echo "Passed checks: $PASSED_CHECKS"

if [ $PASSED_CHECKS -eq $TOTAL_CHECKS ]; then
    print_color $GREEN "✓ All checks passed! Repository structure is complete."
    echo ""
    echo "Next steps:"
    echo "1. Set up Python environment: python -m venv venv && source venv/bin/activate"
    echo "2. Install Python dependencies: pip install -r requirements.txt"
    echo "3. Build firmware: mkdir build && cd build && cmake .. && make"
    echo "4. Run tests: cd tests && ./run_tests.sh"
    exit 0
else
    print_color $RED "✗ Some checks failed ($((TOTAL_CHECKS - PASSED_CHECKS)) failed)"
    echo ""
    echo "Missing or incorrect files need to be addressed."
    exit 1
fi