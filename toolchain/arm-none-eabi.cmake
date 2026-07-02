# ARM Cortex-M toolchain configuration for SES-imagotag E300
# 
# This toolchain file configures CMake for cross-compilation to ARM Cortex-M
# processors using the GNU Arm Embedded Toolchain.

# System name
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Toolchain paths
# Try to find the ARM toolchain automatically
if(NOT DEFINED ARM_TOOLCHAIN_PATH)
    # Common installation paths
    set(ARM_TOOLCHAIN_PATHS
        /usr/bin
        /usr/local/bin
        /opt/homebrew/bin
        /usr/local/opt/arm-none-eabi-gcc/bin
        $ENV{HOME}/.local/bin
        $ENV{HOME}/gcc-arm-none-eabi/bin
        /Applications/ARM/bin
    )
    
    # Find gcc-arm-none-eabi
    find_program(ARM_GCC arm-none-eabi-gcc
        PATHS ${ARM_TOOLCHAIN_PATHS}
        NO_DEFAULT_PATH
    )
    
    if(ARM_GCC)
        get_filename_component(ARM_TOOLCHAIN_PATH ${ARM_GCC} DIRECTORY)
        set(ARM_TOOLCHAIN_PATH ${ARM_TOOLCHAIN_PATH} CACHE PATH "ARM toolchain path")
    else()
        message(FATAL_ERROR "ARM toolchain not found. Please install gcc-arm-none-eabi and set ARM_TOOLCHAIN_PATH")
    endif()
endif()

# Toolchain executables
set(CMAKE_C_COMPILER ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-gcc)
set(CMAKE_AR ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-ar)
set(CMAKE_OBJCOPY ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-objcopy)
set(CMAKE_OBJDUMP ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-objdump)
set(CMAKE_SIZE ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-size)
set(CMAKE_NM ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-nm)
set(CMAKE_STRIP ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-strip)
set(CMAKE_RANLIB ${ARM_TOOLCHAIN_PATH}/arm-none-eabi-ranlib)

# Don't run the linker on compiler check
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Target-specific compiler flags
# Based on QCC710 (likely Cortex-M0+ or Cortex-M4)
set(CPU_FLAGS "-mcpu=cortex-m0plus -mthumb -mfloat-abi=soft")

# Platform-specific definitions
add_definitions(
    -DARM_CORTEX_M
    -D__ARM_ARCH_6M__
    -D__CORTEX_M0PLUS
    -DUSE_HAL_DRIVER
    -DUSE_FULL_ASSERT
)

# Linker script (will be overridden by specific targets)
set(LINKER_SCRIPT "${CMAKE_SOURCE_DIR}/firmware/linker.ld")

# Linker flags
set(COMMON_LINK_FLAGS
    ${CPU_FLAGS}
    -specs=nano.specs
    -specs=nosys.specs
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_PROJECT_NAME}.map
    -Wl,--start-group
    -lc
    -lm
    -lnosys
    -Wl,--end-group
)

# Set linker flags
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} ${COMMON_LINK_FLAGS}")

# Search paths for libraries and includes
set(CMAKE_FIND_ROOT_PATH ${ARM_TOOLCHAIN_PATH})
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# Output file extensions
set(CMAKE_EXECUTABLE_SUFFIX .elf)
set(CMAKE_STATIC_LIBRARY_SUFFIX .a)

# Build artifact targets
function(add_hex_target target)
    add_custom_target(${target}.hex
        COMMAND ${CMAKE_OBJCOPY} -O ihex ${target} ${target}.hex
        DEPENDS ${target}
        COMMENT "Creating HEX file: ${target}.hex"
    )
endfunction()

function(add_bin_target target)
    add_custom_target(${target}.bin
        COMMAND ${CMAKE_OBJCOPY} -O binary ${target} ${target}.bin
        DEPENDS ${target}
        COMMENT "Creating BIN file: ${target}.bin"
    )
endfunction()

function(add_size_target target)
    add_custom_target(${target}.size
        COMMAND ${CMAKE_SIZE} ${target}
        DEPENDS ${target}
        COMMENT "Size report for: ${target}"
    )
endfunction()

function(add_disasm_target target)
    add_custom_target(${target}.disasm
        COMMAND ${CMAKE_OBJDUMP} -d -S ${target} > ${target}.disasm
        DEPENDS ${target}
        COMMENT "Creating disassembly: ${target}.disasm"
    )
endfunction()

# Helper function to create firmware targets with all artifacts
function(add_firmware_target target)
    add_executable(${target} ${ARGN})
    
    # Add artifact targets
    add_hex_target(${target})
    add_bin_target(${target})
    add_size_target(${target})
    add_disasm_target(${target})
    
    # Create combined target
    add_custom_target(${target}_all
        DEPENDS ${target} ${target}.hex ${target}.bin ${target}.size ${target}.disasm
        COMMENT "Build all artifacts for ${target}"
    )
endfunction()

# Print toolchain information
message(STATUS "ARM Toolchain Configuration:")
message(STATUS "  Toolchain path: ${ARM_TOOLCHAIN_PATH}")
message(STATUS "  C compiler:     ${CMAKE_C_COMPILER}")
message(STATUS "  C++ compiler:   ${CMAKE_CXX_COMPILER}")
message(STATUS "  CPU flags:      ${CPU_FLAGS}")
message(STATUS "  Linker script:  ${LINKER_SCRIPT}")