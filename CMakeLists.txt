# CMake build system for SES-imagotag E300 open firmware
# 
# This CMake configuration supports:
# - Cross-compilation for ARM Cortex-M (QCC710)
# - Multiple build types (Debug, Release, MinSizeRel)
# - Unit testing framework
# - Documentation generation
# - Firmware packaging

cmake_minimum_required(VERSION 3.20)
project(ses-imagotag VERSION 0.1.0 LANGUAGES C CXX ASM)

# Set default build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug" CACHE STRING "Build type" FORCE)
endif()

# Project metadata
set(PROJECT_DESCRIPTION "Open firmware and reverse engineering platform for SES-imagotag E300")
set(PROJECT_HOMEPAGE "https://github.com/Night-Traders-Dev/SES-imagotag")
set(PROJECT_LICENSE "MIT")

# Detect target architecture
if(NOT DEFINED TARGET_ARCH)
    set(TARGET_ARCH "arm-cortex-m0plus" CACHE STRING "Target architecture")
endif()

# Toolchain configuration
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    # Look for toolchain file in common locations
    set(TOOLCHAIN_PATHS
        ${CMAKE_SOURCE_DIR}/toolchain
        ${CMAKE_SOURCE_DIR}/cmake/toolchain
        /usr/share/cmake/arm-none-eabi-toolchain.cmake
    )
    
    foreach(path IN LISTS TOOLCHAIN_PATHS)
        if(EXISTS ${path}/arm-none-eabi.cmake)
            set(CMAKE_TOOLCHAIN_FILE ${path}/arm-none-eabi.cmake)
            break()
        endif()
    endforeach()
endif()

# Include toolchain if found
if(EXISTS ${CMAKE_TOOLCHAIN_FILE})
    message(STATUS "Using toolchain file: ${CMAKE_TOOLCHAIN_FILE}")
    include(${CMAKE_TOOLCHAIN_FILE})
else()
    message(WARNING "No toolchain file found. Using host compiler.")
endif()

# Build options
option(BUILD_FIRMWARE "Build firmware binaries" ON)
option(BUILD_SDK "Build SDK libraries" ON)
option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_EXAMPLES "Build example applications" ON)
option(BUILD_DOCS "Build documentation" OFF)
option(ENABLE_DEBUG "Enable debug features" ON)
option(ENABLE_OPTIMIZE "Enable compiler optimizations" OFF)
option(ENABLE_LTO "Enable link-time optimization" OFF)
option(ENABLE_ASSERTIONS "Enable assertions" ON)
option(ENABLE_STATS "Enable runtime statistics" ON)

# Compiler flags configuration
set(COMMON_FLAGS "")
set(COMMON_C_FLAGS "")
set(COMMON_CXX_FLAGS "")
set(LINKER_FLAGS "")

# Common flags for all builds
list(APPEND COMMON_FLAGS
    -Wall
    -Wextra
    -Werror
    -Wno-unused-parameter
    -Wno-unused-function
    -Wno-unused-variable
    -ffunction-sections
    -fdata-sections
    -fno-common
    -fno-builtin
    -fno-exceptions
    -fno-unwind-tables
    -fno-asynchronous-unwind-tables
)

# C-specific flags
list(APPEND COMMON_C_FLAGS
    -std=gnu11
    -Wstrict-prototypes
    -Wmissing-prototypes
)

# C++-specific flags (if used)
list(APPEND COMMON_CXX_FLAGS
    -std=gnu++17
    -fno-rtti
    -fno-threadsafe-statics
)

# Debug flags
if(ENABLE_DEBUG)
    list(APPEND COMMON_FLAGS
        -g
        -Og
    )
endif()

# Optimization flags
if(ENABLE_OPTIMIZE)
    list(APPEND COMMON_FLAGS
        -O2
        -flto
    )
endif()

# Build type specific flags
set(CMAKE_C_FLAGS_DEBUG "-O0 -g -DDEBUG")
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g -DDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_C_FLAGS_MINSIZEREL "-Os -DNDEBUG")
set(CMAKE_CXX_FLAGS_MINSIZEREL "-Os -DNDEBUG")
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O2 -g -DNDEBUG")
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-O2 -g -DNDEBUG")

# Linker flags
list(APPEND LINKER_FLAGS
    -nostartfiles
    -nodefaultlibs
    -nostdlib
    -Wl,--gc-sections
    -Wl,--print-memory-usage
    -Wl,--cref
)

# Apply common flags
add_compile_options(${COMMON_FLAGS})
add_compile_options($<$<COMPILE_LANGUAGE:C>:${COMMON_C_FLAGS}>)
add_compile_options($<$<COMPILE_LANGUAGE:CXX>:${COMMON_CXX_FLAGS}>)
add_link_options(${LINKER_FLAGS})

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/sdk/include
    ${CMAKE_SOURCE_DIR}/firmware
    ${CMAKE_SOURCE_DIR}/firmware/kernel
    ${CMAKE_SOURCE_DIR}/firmware/hal
    ${CMAKE_SOURCE_DIR}/firmware/drivers
    ${CMAKE_SOURCE_DIR}/firmware/middleware
)

# Add subdirectories based on build options
if(BUILD_SDK)
    add_subdirectory(sdk)
endif()

if(BUILD_FIRMWARE)
    add_subdirectory(firmware)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BUILD_DOCS)
    # Documentation generation
    find_package(Doxygen)
    if(Doxygen_FOUND)
        set(DOXYGEN_OUTPUT_DIR ${CMAKE_BINARY_DIR}/docs)
        set(DOXYGEN_INPUT ${CMAKE_SOURCE_DIR}/sdk/include ${CMAKE_SOURCE_DIR}/docs)
        set(DOXYGEN_FILE_PATTERNS *.h *.md)
        
        doxygen_add_docs(docs
            ${DOXYGEN_INPUT}
            COMMENT "Generating API documentation"
        )
    else()
        message(WARNING "Doxygen not found - documentation will not be generated")
    endif()
endif()

# Packaging targets
add_custom_target(package ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/package
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_BINARY_DIR}/firmware ${CMAKE_BINARY_DIR}/package/firmware
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/tools ${CMAKE_BINARY_DIR}/package/tools
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/README.md ${CMAKE_BINARY_DIR}/package
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/LICENSE ${CMAKE_BINARY_DIR}/package
    COMMAND ${CMAKE_COMMAND} -E tar czf ${CMAKE_BINARY_DIR}/ses-imagotag-${PROJECT_VERSION}.tar.gz --format=gnutar package
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Creating package: ses-imagotag-${PROJECT_VERSION}.tar.gz"
)

# Installation targets
install(DIRECTORY ${CMAKE_SOURCE_DIR}/sdk/include DESTINATION include/ses-imagotag)
install(DIRECTORY ${CMAKE_SOURCE_DIR}/tools DESTINATION .)
install(FILES ${CMAKE_SOURCE_DIR}/README.md ${CMAKE_SOURCE_DIR}/LICENSE DESTINATION .)

# Custom targets for common operations
add_custom_target(flash
    COMMAND echo "Flashing firmware to device..."
    COMMAND echo "Use: openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c \"program ${CMAKE_BINARY_DIR}/firmware/app.elf verify reset exit\""
    COMMENT "Flash firmware to device (update command for actual hardware)"
)

add_custom_target(debug
    COMMAND echo "Starting debug session..."
    COMMAND echo "Use: arm-none-eabi-gdb ${CMAKE_BINARY_DIR}/firmware/app.elf -ex \"target remote localhost:3333\""
    COMMENT "Start debug session with GDB"
)

add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target clean
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Clean build directory completely"
)

# Print build summary
message(STATUS "")
message(STATUS "==============================================")
message(STATUS "SES-imagotag E300 Build Configuration")
message(STATUS "==============================================")
message(STATUS "Project:        ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "Build type:     ${CMAKE_BUILD_TYPE}")
message(STATUS "Target:         ${TARGET_ARCH}")
message(STATUS "Toolchain:      ${CMAKE_TOOLCHAIN_FILE}")
message(STATUS "")
message(STATUS "Build options:")
message(STATUS "  Firmware:     ${BUILD_FIRMWARE}")
message(STATUS "  SDK:          ${BUILD_SDK}")
message(STATUS "  Tests:        ${BUILD_TESTS}")
message(STATUS "  Examples:     ${BUILD_EXAMPLES}")
message(STATUS "  Docs:         ${BUILD_DOCS}")
message(STATUS "")
message(STATUS "Feature flags:")
message(STATUS "  Debug:        ${ENABLE_DEBUG}")
message(STATUS "  Optimize:     ${ENABLE_OPTIMIZE}")
message(STATUS "  LTO:          ${ENABLE_LTO}")
message(STATUS "  Assertions:   ${ENABLE_ASSERTIONS}")
message(STATUS "  Statistics:   ${ENABLE_STATS}")
message(STATUS "==============================================")
message(STATUS "")

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)