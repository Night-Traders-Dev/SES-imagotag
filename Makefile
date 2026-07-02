# Makefile for SES-imagotag E300 project
#
# Simple build system for those who prefer Make over CMake
# Provides common targets and delegates to CMake for actual building

.PHONY: all configure build clean help

# Default target
all: configure build

# Configuration
configure:
	@echo "Configuring project with CMake..."
	@mkdir -p build
	@cd build && cmake .. -DCMAKE_BUILD_TYPE=Debug

# Build
build:
	@echo "Building project..."
	@cd build && make -j$(nproc)

# Clean
clean:
	@echo "Cleaning build directory..."
	@rm -rf build

# Full clean (including CMake cache)
distclean: clean
	@echo "Cleaning all generated files..."
	@rm -rf build package *.hex *.bin *.elf *.map

# Flash to device (requires hardware)
flash:
	@echo "Flashing firmware to device..."
	@echo "Note: Update this target with your specific flashing command"
	@echo "Example: openocd -f interface/stlink.cfg -f target/stm32f1x.cfg \\"
	@echo "  -c \"program build/firmware/app.elf verify reset exit\""

# Debug
debug:
	@echo "Starting debug session..."
	@echo "Note: Update this target with your specific debug command"
	@echo "Example: arm-none-eabi-gdb build/firmware/app.elf \\"
	@echo "  -ex \"target remote localhost:3333\""

# Test
test:
	@echo "Running tests..."
	@cd build && ctest --output-on-failure

# Package
package:
	@echo "Creating distribution package..."
	@cd build && make package

# Documentation
docs:
	@echo "Building documentation..."
	@cd build && make docs

# SDK only
sdk:
	@echo "Building SDK only..."
	@mkdir -p build
	@cd build && cmake .. -DBUILD_FIRMWARE=OFF -DBUILD_TESTS=OFF
	@cd build && make -j$(nproc)

# Firmware only
firmware:
	@echo "Building firmware only..."
	@mkdir -p build
	@cd build && cmake .. -DBUILD_SDK=OFF -DBUILD_TESTS=OFF
	@cd build && make -j$(nproc)

# Help
help:
	@echo "SES-imagotag E300 Build System"
	@echo ""
	@echo "Available targets:"
	@echo "  all           - Configure and build everything (default)"
	@echo "  configure     - Run CMake configuration"
	@echo "  build         - Build project"
	@echo "  clean         - Clean build directory"
	@echo "  distclean     - Clean everything including CMake cache"
	@echo "  flash         - Flash firmware to device (update command needed)"
	@echo "  debug         - Start debug session (update command needed)"
	@echo "  test          - Run tests"
	@echo "  package       - Create distribution package"
	@echo "  docs          - Build documentation"
	@echo "  sdk           - Build SDK only"
	@echo "  firmware      - Build firmware only"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "For more control, use CMake directly from the build directory"
	@echo "  cd build && cmake .. -D<OPTION>=<VALUE>"
	@echo ""
	@echo "Common CMake options:"
	@echo "  -DCMAKE_BUILD_TYPE=Debug|Release|MinSizeRel"
	@echo "  -DBUILD_FIRMWARE=ON|OFF"
	@echo "  -DBUILD_SDK=ON|OFF"
	@echo "  -DBUILD_TESTS=ON|OFF"
	@echo "  -DBUILD_EXAMPLES=ON|OFF"