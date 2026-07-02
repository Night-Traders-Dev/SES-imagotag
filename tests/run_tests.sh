#!/bin/bash
# Test runner script for SES-imagotag firmware tests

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

# Print test result
print_result() {
    if [ $1 -eq 0 ]; then
        print_color $GREEN "✓ $2"
    else
        print_color $RED "✗ $2"
        FAILED=1
    fi
}

# Build and run a test
run_test() {
    local test_name=$1
    local test_file=$2
    
    print_color $YELLOW "Building $test_name..."
    
    # Build the test
    gcc -I../sdk/include -I../sdk/include/hal -I../sdk/include/utilities \
        -std=c99 -Wall -Wextra -Werror -g -O0 \
        -o "${test_file%.c}" "$test_file"
    
    if [ $? -eq 0 ]; then
        print_color $YELLOW "Running $test_name..."
        "./${test_file%.c}"
        local result=$?
        print_result $result "$test_name"
    else
        print_color $RED "Build failed for $test_name"
        FAILED=1
    fi
}

# Initialize
FAILED=0
cd "$(dirname "$0")"

print_header "SES-imagotag Test Suite"
echo "Starting tests at $(date)"
echo ""

# Run unit tests
print_header "Unit Tests"
run_test "HAL GPIO Test" "unit/test_hal_gpio.c"
run_test "Error System Test" "unit/test_error_system.c"

# Run integration tests
print_header "Integration Tests"
run_test "SDK Integration Test" "integration/test_sdk_integration.c"

# Check for failed tests
echo ""
if [ $FAILED -eq 0 ]; then
    print_color $GREEN "=== All tests passed ==="
    echo ""
    echo "Summary:"
    echo "  - Unit tests: 2 passed"
    echo "  - Integration tests: 1 passed"
    echo "  - Total: 3 passed"
else
    print_color $RED "=== Some tests failed ==="
    exit 1
fi

echo ""
echo "Tests completed at $(date)"