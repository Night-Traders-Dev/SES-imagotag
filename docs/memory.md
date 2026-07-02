# Memory Architecture

## Overview

This document describes the memory architecture of the SES-imagotag E300 device based on the Qualcomm QCC710 SoC. Memory layout information is critical for firmware development, debugging, and optimization.

## Memory Map Estimation

**Note:** The following memory map is estimated based on typical ARM Cortex-M devices and similar BLE SoCs. Actual addresses will be determined through hardware analysis.

### Flash Memory (Non-Volatile)

```
0x00000000 - 0x0000FFFF: Bootloader Region (64KB)
   0x00000000 - 0x000000FF: Vector Table
   0x00000100 - 0x00000FFF: Bootloader Code
   0x00001000 - 0x00001FFF: Bootloader Data
   0x00002000 - 0x00003FFF: Bootloader Configuration
   0x00004000 - 0x0000FFFF: Reserved/Unused

0x00010000 - 0x0007FFFF: Application Firmware (448KB)
   0x00010000 - 0x00010FFF: Vector Table (Remapped)
   0x00011000 - 0x0003FFFF: .text (Code)
   0x00040000 - 0x00043FFF: .rodata (Read-only data)
   0x00044000 - 0x00047FFF: .data (Initialized data)
   0x00048000 - 0x0004BFFF: .bss (Uninitialized data)
   0x0004C000 - 0x0007FFFF: Application-specific data

0x00080000 - 0x000BFFFF: Configuration Storage (256KB)
   0x00080000 - 0x00083FFF: Device Settings
   0x00084000 - 0x00087FFF: Display Configuration
   0x00088000 - 0x0008BFFF: BLE Configuration
   0x0008C000 - 0x0008FFFF: User Data
   0x00090000 - 0x000BFFFF: Reserved

0x000C0000 - 0x000FFFFF: Factory/Recovery Region (256KB)
   0x000C0000 - 0x000CFFFF: Factory Configuration
   0x000D0000 - 0x000DFFFF: Recovery Firmware
   0x000E0000 - 0x000EFFFF: Manufacturing Data
   0x000F0000 - 0x000FFFFF: Reserved
```

### RAM Memory (Volatile)

```
0x20000000 - 0x2000FFFF: System RAM (64KB)
   0x20000000 - 0x20000FFF: Stack (4KB)
   0x20001000 - 0x20001FFF: Heap (4KB)
   0x20002000 - 0x20002FFF: System Data (4KB)
   0x20003000 - 0x20003FFF: BLE Stack (4KB)
   0x20004000 - 0x20004FFF: Display Buffer (4KB)
   0x20005000 - 0x20005FFF: Application Data (4KB)
   0x20006000 - 0x2000FFFF: General Purpose (40KB)

0x20010000 - 0x2003FFFF: Additional RAM if available (192KB)
   [Usage TBD based on actual RAM size]
```

### Peripheral Memory Map

```
0x40000000 - 0x4000FFFF: APB1 Peripherals
   0x40000000 - 0x40000FFF: GPIO Port A
   0x40001000 - 0x40001FFF: GPIO Port B
   0x40002000 - 0x40002FFF: SPI1
   0x40003000 - 0x40003FFF: SPI2
   0x40004000 - 0x40004FFF: I2C1
   0x40005000 - 0x40005FFF: I2C2
   0x40006000 - 0x40006FFF: USART1
   0x40007000 - 0x40007FFF: USART2

0x40010000 - 0x4001FFFF: APB2 Peripherals
   0x40010000 - 0x40010FFF: Timer 1
   0x40011000 - 0x40011FFF: Timer 2
   0x40012000 - 0x40012FFF: RTC
   0x40013000 - 0x40013FFF: Watchdog
   0x40014000 - 0x40014FFF: ADC
   0x40015000 - 0x40015FFF: DAC

0x40020000 - 0x4002FFFF: AHB1 Peripherals
   0x40020000 - 0x40020FFF: DMA1
   0x40021000 - 0x40021FFF: DMA2
   0x40022000 - 0x40022FFF: CRC
   0x40023000 - 0x40023FFF: Flash Interface

0x40080000 - 0x4008FFFF: AHB2 Peripherals
   0x40080000 - 0x40080FFF: GPIO Port C
   0x40081000 - 0x40081FFF: GPIO Port D
   0x40082000 - 0x40082FFF: GPIO Port E

0x50000000 - 0x5000FFFF: BLE Radio Registers
   0x50000000 - 0x50000FFF: Radio Control
   0x50001000 - 0x50001FFF: BLE Stack Control
   0x50002000 - 0x50002FFF: Security Engine

0xE0000000 - 0xE00FFFFF: Cortex-M System Peripherals
   0xE000E000 - 0xE000EFFF: NVIC
   0xE000ED00 - 0xE000EDFF: System Control Block
   0xE000EF00 - 0xE000EFFF: Debug Control
```

## Memory Regions Detail

### Bootloader Region (0x00000000 - 0x0000FFFF)

#### Vector Table (0x00000000 - 0x000000FF)
```c
typedef struct {
    uint32_t initial_sp;           // Initial stack pointer
    uint32_t reset_handler;        // Reset handler
    uint32_t nmi_handler;          // NMI handler
    uint32_t hardfault_handler;    // Hard fault handler
    uint32_t memmanage_handler;    // Memory management fault handler
    uint32_t busfault_handler;     // Bus fault handler
    uint32_t usagefault_handler;   // Usage fault handler
    uint32_t reserved1[4];         // Reserved
    uint32_t svc_handler;          // SVC handler
    uint32_t debugmon_handler;     // Debug monitor handler
    uint32_t reserved2;            // Reserved
    uint32_t pendsv_handler;       // PendSV handler
    uint32_t systick_handler;      // SysTick handler
    // Additional interrupt vectors...
} vector_table_t;
```

#### Bootloader Header (0x00000100 - 0x0000013F)
```c
typedef struct {
    uint32_t magic;                // Bootloader magic number (0xDEADBEEF)
    uint32_t version_major;        // Major version
    uint32_t version_minor;        // Minor version
    uint32_t version_patch;        // Patch version
    uint32_t build_date;           // Build timestamp
    uint32_t app_start_address;    // Application start address
    uint32_t app_size;             // Application size in bytes
    uint32_t app_crc32;            // Application CRC32 checksum
    uint32_t flags;                // Configuration flags
    uint32_t reserved[6];          // Reserved for future use
} bootloader_header_t;
```

### Application Region (0x00010000 - 0x0007FFFF)

#### Application Header (0x00010000 - 0x0001003F)
```c
typedef struct {
    uint32_t magic;                // Application magic number (0xFEEDFACE)
    uint32_t version_major;        // Major version
    uint32_t version_minor;        // Minor version
    uint32_t version_patch;        // Patch version
    uint32_t build_date;           // Build timestamp
    uint32_t entry_point;          // Reset handler address
    uint32_t initial_sp;           // Initial stack pointer
    uint32_t text_size;            // .text section size
    uint32_t data_size;            // .data section size
    uint32_t bss_size;             // .bss section size
    uint32_t rodata_size;          // .rodata section size
    uint32_t total_size;           // Total firmware size
    uint32_t crc32;                // Whole image CRC32
    uint32_t reserved[3];          // Reserved
} application_header_t;
```

#### Section Layout
```
.text section:    0x00011000 - (0x00011000 + text_size - 1)
.rodata section:  After .text, aligned to 4KB boundary
.data section:    After .rodata, aligned to 4KB boundary
.bss section:     After .data, not stored in flash (zero-initialized)
```

### Configuration Storage (0x00080000 - 0x000BFFFF)

#### Device Settings (0x00080000 - 0x00080FFF)
```c
typedef struct {
    // Device identification
    char device_name[32];
    uint8_t mac_address[6];
    uint32_t serial_number;
    
    // Display settings
    uint8_t display_contrast;
    uint8_t refresh_mode;
    uint16_t sleep_timeout_ms;
    
    // BLE settings
    uint16_t adv_interval_ms;
    int8_t tx_power_dbm;
    uint8_t security_level;
    
    // Power management
    uint16_t deep_sleep_timeout_ms;
    uint8_t battery_save_mode;
    
    // Checksum
    uint32_t crc32;
} device_settings_t;
```

#### Display Configuration (0x00084000 - 0x00084FFF)
```c
typedef struct {
    // Current display state
    uint8_t framebuffer[4096];     // 248x128 pixels = 3968 bytes
    uint16_t cursor_x;
    uint16_t cursor_y;
    uint8_t font_id;
    
    // Display calibration
    int8_t temperature_offset;
    uint16_t refresh_count;
    uint32_t last_update_time;
    
    // Partial update tracking
    uint16_t dirty_x1, dirty_y1;
    uint16_t dirty_x2, dirty_y2;
    bool partial_update_pending;
} display_config_t;
```

## RAM Usage Analysis

### Stack Usage
The stack grows downward from the top of RAM. Typical usage:

```c
// Stack frame for typical function
typedef struct {
    uint32_t r0;      // Function arguments
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r12;     // Temporary register
    uint32_t lr;      // Link register
    uint32_t pc;      // Program counter
    uint32_t psr;     // Program status register
} stack_frame_t;

// Maximum stack depth estimation
#define MAX_STACK_DEPTH 1024  // 1KB stack should be sufficient for most operations
```

### Heap Management
Simple heap implementation for dynamic memory allocation:

```c
typedef struct {
    uint8_t *start;          // Start of heap memory
    uint8_t *end;            // End of heap memory
    uint8_t *current;        // Current allocation pointer
    size_t total_size;       // Total heap size
    size_t used_size;        // Currently used size
    size_t max_used;         // Maximum used (for analysis)
} heap_t;

// Simple malloc/free implementation
void *simple_malloc(size_t size) {
    // Implementation with alignment and bounds checking
}

void simple_free(void *ptr) {
    // Simple implementation (may not coalesce free blocks)
}
```

### Display Buffer
The display buffer stores the current screen contents:

```c
// Framebuffer organization
// 248 pixels wide = 31 bytes per row (248 / 8)
// 128 rows = 3968 bytes total

typedef struct {
    uint8_t data[4096];      // 4KB buffer with padding
    bool dirty;              // Whether buffer has changed
    uint16_t dirty_start;    // First dirty row
    uint16_t dirty_end;      // Last dirty row
} framebuffer_t;
```

## Memory Protection

### Flash Protection
The QCC710 likely supports flash protection features:

```c
typedef enum {
    FLASH_PROT_NONE = 0,     // No protection
    FLASH_PROT_READ = 1,     // Read protection
    FLASH_PROT_WRITE = 2,    // Write protection
    FLASH_PROT_RW = 3,       // Read/write protection
    FLASH_PROT_FULL = 4      // Full protection (requires mass erase)
} flash_protection_level_t;

// Functions to manage flash protection
int set_flash_protection(flash_protection_level_t level);
flash_protection_level_t get_flash_protection(void);
```

### RAM Protection
MPU (Memory Protection Unit) configuration for Cortex-M:

```c
typedef struct {
    uint32_t region_base;    // Region base address
    uint32_t region_size;    // Region size
    uint8_t access_perms;    // Access permissions
    uint8_t execute_never;   // Execute never flag
    uint8_t region_number;   // MPU region number
} mpu_region_t;

// Example MPU regions
mpu_region_t mpu_regions[] = {
    // Protect bootloader region
    {0x00000000, MPU_REGION_SIZE_64KB, 
     MPU_ACCESS_PRIV_RO, 1, 0},
    
    // Protect peripheral regions
    {0x40000000, MPU_REGION_SIZE_1MB,
     MPU_ACCESS_PRIV_RW, 1, 1},
     
    // Normal RAM access
    {0x20000000, MPU_REGION_SIZE_64KB,
     MPU_ACCESS_FULL, 0, 2},
};
```

## Memory Testing

### RAM Test Patterns
```c
// Basic RAM test functions
bool test_ram_data_bus(void) {
    // Test each data bit independently
    volatile uint32_t *test_addr = (uint32_t*)0x20000000;
    
    for (uint32_t pattern = 0x00000001; pattern != 0; pattern <<= 1) {
        *test_addr = pattern;
        if (*test_addr != pattern) return false;
    }
    return true;
}

bool test_ram_address_bus(void) {
    // Test each address bit
    volatile uint32_t *base = (uint32_t*)0x20000000;
    
    // Write unique values to power-of-two addresses
    for (int i = 0; i < 16; i++) {  // Test 16 address bits (64KB)
        uint32_t offset = 1 << i;
        if (offset >= 0x10000) break;  // Stay within 64KB
        
        base[offset / 4] = offset;  // Write offset as value
    }
    
    // Verify all values
    for (int i = 0; i < 16; i++) {
        uint32_t offset = 1 << i;
        if (offset >= 0x10000) break;
        
        if (base[offset / 4] != offset) return false;
    }
    
    return true;
}
```

### Flash Integrity Checks
```c
// Verify flash contents
bool verify_flash_integrity(uint32_t start_addr, uint32_t size, uint32_t expected_crc) {
    uint32_t calculated_crc = 0;
    
    // Simple CRC32 calculation
    for (uint32_t i = 0; i < size; i += 4) {
        uint32_t word = *(uint32_t*)(start_addr + i);
        calculated_crc = crc32_update(calculated_crc, &word, sizeof(word));
    }
    
    return calculated_crc == expected_crc;
}

// Check for flash corruption
bool check_flash_corruption(void) {
    // Check application header CRC
    application_header_t *header = (application_header_t*)0x00010000;
    
    if (header->magic != 0xFEEDFACE) return false;
    
    // Calculate CRC of application
    uint32_t calculated_crc = calculate_flash_crc(
        0x00010000 + sizeof(application_header_t),
        header->total_size - sizeof(application_header_t)
    );
    
    return calculated_crc == header->crc32;
}
```

## Linker Script Considerations

### Typical Linker Script Structure
```
MEMORY
{
    FLASH (rx) : ORIGIN = 0x00010000, LENGTH = 448K
    RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    .text : {
        KEEP(*(.vectors))
        *(.text*)
        *(.rodata*)
    } > FLASH
    
    .data : {
        _sdata = .;
        *(.data*)
        _edata = .;
    } > RAM AT > FLASH
    
    .bss : {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        _ebss = .;
    } > RAM
    
    .stack : {
        . = ALIGN(8);
        _sstack = .;
        . = . + 4K;
        _estack = .;
    } > RAM
    
    .heap : {
        . = ALIGN(8);
        _sheap = .;
        . = . + 4K;
        _eheap = .;
    } > RAM
}
```

### Memory Alignment Requirements
- **Stack pointer:** Must be 8-byte aligned (ARM AAPCS)
- **Flash writes:** Must be word-aligned (4 bytes)
- **DMA transfers:** Should be aligned to bus width
- **MPU regions:** Must be aligned to region size

## Power Management Impact

### Memory Retention in Sleep Modes
Different sleep modes affect memory retention:

```c
typedef enum {
    SLEEP_MODE_ACTIVE = 0,   // All memory retained
    SLEEP_MODE_IDLE = 1,     // All memory retained
    SLEEP_MODE_SLEEP = 2,    // RAM retained, peripherals may lose state
    SLEEP_MODE_DEEP_SLEEP = 3, // Only backup RAM retained
} sleep_mode_t;

// Memory regions that are retained in each mode
const uint32_t retained_regions[] = {
    0x20000000,  // Main RAM (retained in sleep)
    0x40000000,  // Peripherals (may lose state)
    0x50000000,  // BLE registers (special handling needed)
};
```

### Flash Access During Sleep
Flash memory typically cannot be accessed during deep sleep:

```c
// Plan flash operations around sleep cycles
void schedule_flash_operation(void) {
    // Wake from sleep if needed
    if (current_sleep_mode > SLEEP_MODE_SLEEP) {
        wake_from_sleep();
    }
    
    // Perform flash operation
    flash_write_data();
    
    // Return to sleep if appropriate
    if (should_sleep()) {
        enter_sleep_mode();
    }
}
```

## Debugging Memory Issues

### Common Memory Problems
1. **Stack Overflow**
   - Symptoms: Corrupted data, hard faults
   - Detection: Stack canary, MPU protection
   - Prevention: Adequate stack size, avoid deep recursion

2. **Heap Fragmentation**
   - Symptoms: Allocation failures over time
   - Detection: Heap usage tracking
   - Prevention: Fixed-size pools, avoid frequent alloc/free

3. **Memory Leaks**
   - Symptoms: RAM usage grows over time
   - Detection: Allocation tracking, periodic checks
   - Prevention: RAII patterns, automatic cleanup

4. **Alignment Faults**
   - Symptoms: Hard faults on unaligned access
   - Detection: Hard fault handler analysis
   - Prevention: Proper alignment in data structures

### Debug Tools
```c
// Memory debug utilities
void dump_memory_usage(void) {
    printf("Stack usage: %u/%u bytes\n", 
           calculate_stack_usage(), 
           TOTAL_STACK_SIZE);
    printf("Heap usage: %u/%u bytes\n",
           heap.used_size,
           heap.total_size);
    printf("Max heap used: %u bytes\n",
           heap.max_used);
}

// Memory integrity check
bool check_memory_integrity(void) {
    // Check stack canary
    if (stack_canary != EXPECTED_CANARY) {
        printf("Stack overflow detected!\n");
        return false;
    }
    
    // Check heap integrity
    if (!check_heap_integrity()) {
        printf("Heap corruption detected!\n");
        return false;
    }
    
    return true;
}
```

## Discovery Process

### Determining Actual Memory Layout
The actual memory layout will be discovered through:

1. **Data Sheet Analysis** - If QCC710 documentation becomes available
2. **Register Reading** - Reading chip identification registers
3. **Memory Testing** - Probing address ranges for valid responses
4. **Factory Firmware Analysis** - Examining linker scripts in existing firmware

### Memory Discovery Tools
```python
# tools/memory_discover.py
def discover_memory_map(debugger):
    """Discover memory map by probing address ranges."""
    
    memory_map = {}
    
    # Probe flash memory
    flash_ranges = probe_range(0x00000000, 0x01000000, debugger)
    if flash_ranges:
        memory_map['flash'] = flash_ranges
        
    # Probe RAM memory
    ram_ranges = probe_range(0x20000000, 0x21000000, debugger)
    if ram_ranges:
        memory_map['ram'] = ram_ranges
        
    # Probe peripheral space
    peripheral_ranges = probe_range(0x40000000, 0x60000000, debugger)
    if peripheral_ranges:
        memory_map['peripherals'] = peripheral_ranges
        
    return memory_map

def probe_range(start, end, debugger):
    """Probe a memory range for valid addresses."""
    valid_ranges = []
    current_start = None
    
    for address in range(start, end, 0x1000):  # Probe in 4KB chunks
        try:
            # Try to read from address
            value = debugger.read_memory(address, 4)
            
            # If we can read it, it's likely valid memory
            if current_start is None:
                current_start = address
                
        except Exception:
            # Memory access failed, end of current range
            if current_start is not None:
                valid_ranges.append((current_start, address - 1))
                current_start = None
                
    return valid_ranges
```

## Future Updates

This memory map will be updated as more information becomes available through hardware analysis and documentation discovery. Key areas for future refinement:

1. **Exact Flash/RAM sizes** - Determined through chip identification
2. **Peripheral addresses** - Mapped through register discovery
3. **Memory protection features** - Discovered through experimentation
4. **Power management regions** - Determined through sleep mode testing

All discoveries should be documented and incorporated into this memory map to create an accurate reference for firmware development.