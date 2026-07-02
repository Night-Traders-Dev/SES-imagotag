# Device Recovery Procedures

## Overview

This document provides comprehensive recovery procedures for the SES-imagotag E300 device. Recovery may be needed in cases of firmware corruption, bricking, or other failures during development and testing.

## Recovery Scenarios

### Scenario 1: Soft Brick
**Symptoms:**
- Device boots but hangs or crashes
- BLE not advertising properly
- Display shows corrupted images
- Buttons/LEDs not responding correctly

**Likely Causes:**
- Buggy application firmware
- Corrupted configuration data
- Peripheral initialization issues

### Scenario 2: Hard Brick  
**Symptoms:**
- No signs of life (no display, no BLE)
- Cannot enter bootloader mode
- Debug interface not responding
- Device appears completely dead

**Likely Causes:**
- Corrupted bootloader
- Incorrect flash programming
- Power supply issues
- Hardware damage

### Scenario 3: Partial Failure
**Symptoms:**
- Specific features not working (e.g., display but no BLE)
- Intermittent failures
- Performance degradation

**Likely Causes:**
- Driver bugs
- Resource conflicts
- Timing issues

## Recovery Toolchain

### Essential Tools
#### Hardware
- **Debug Probe:** ST-Link V2, J-Link, Black Magic Probe
- **Serial Adapter:** FTDI FT232, CP2102
- **Multimeter:** For voltage and continuity checks
- **Power Supply:** Current-limited, adjustable if possible
- **Pogo Pins/Test Clips:** For connecting to test points

#### Software
- **OpenOCD:** For SWD/JTAG programming
- **pyOCD:** Alternative Python-based debugger
- **GDB:** ARM GNU Debugger
- **Serial Terminal:** minicom, picocom, screen
- **Custom Tools:** From this repository

### Recovery Firmware Images
```
recovery/
├── bootloader_minimal.bin    # Minimal bootloader
├── recovery_app.bin          # Recovery application
├── factory_reset.bin         # Factory reset tool
├── diagnostic.bin            # Hardware diagnostics
└── blank_flash.bin           # Blank flash (all 0xFF)
```

## Recovery Procedures

### Procedure 1: Soft Reset

#### Method A: Button Combination
```python
# Try factory reset button combination
# This needs to be discovered through hardware analysis

def attempt_button_recovery():
    """Attempt recovery via button combination."""
    
    # Common button combinations for embedded devices:
    # 1. Hold button during power-on
    # 2. Press button sequence
    # 3. Hold multiple buttons
    
    combinations = [
        {"buttons": ["BTN1"], "hold_time": 5000, "action": "enter_bootloader"},
        {"buttons": ["BTN1", "BTN2"], "hold_time": 3000, "action": "factory_reset"},
        {"buttons": ["BTN1"], "press_count": 3, "action": "recovery_mode"},
    ]
    
    for combo in combinations:
        if test_button_combination(combo):
            return combo["action"]
    
    return None
```

#### Method B: BLE Recovery Service
If device still advertises:
```python
def ble_recovery_procedure(mac_address):
    """Attempt recovery via BLE if device is advertising."""
    
    scanner = BLEScanner()
    devices = scanner.scan()
    
    for device in devices:
        if device.address == mac_address:
            # Connect to recovery service (if exists)
            with device.connect() as conn:
                services = conn.discover_services()
                
                # Look for recovery service
                recovery_service = find_service_by_uuid(services, RECOVERY_SERVICE_UUID)
                
                if recovery_service:
                    # Execute recovery commands
                    return execute_recovery_commands(conn, recovery_service)
    
    return False
```

### Procedure 2: Bootloader Recovery

#### Entering Bootloader Mode
1. **Hardware Method:**
   ```
   Steps:
   1. Ensure device is powered off
   2. Connect BOOT pin to VDD (3.3V)
   3. Pulse RESET pin (low then high)
   4. Release BOOT pin
   5. Device should be in bootloader mode
   ```

2. **Software Method (if some code runs):**
   ```c
   // Jump to bootloader from application
   void jump_to_bootloader(void) {
       // Disable interrupts
       __disable_irq();
       
       // Set vector table offset
       SCB->VTOR = BOOTLOADER_BASE_ADDRESS;
       
       // Set stack pointer from bootloader vector table
       uint32_t *bootloader_vtor = (uint32_t*)BOOTLOADER_BASE_ADDRESS;
       __set_MSP(bootloader_vtor[0]);
       
       // Jump to bootloader reset handler
       void (*bootloader_reset)(void) = (void (*)(void))bootloader_vtor[1];
       bootloader_reset();
   }
   ```

#### Bootloader Communication
```python
# tools/bootloader_console.py
class BootloaderConsole:
    def __init__(self, port, baudrate=115200):
        self.serial = serial.Serial(port, baudrate, timeout=1)
        
    def enter_bootloader(self):
        """Send bootloader enter sequence."""
        # Common sequences:
        # 1. 'b' or 'B' character
        # 2. Specific byte sequence
        # 3. Break signal
        
        sequences = [
            b'b\r\n',
            b'BOOT\r\n',
            b'\x01\x02\x03\x04',  # Magic sequence
        ]
        
        for seq in sequences:
            self.serial.write(seq)
            response = self.serial.read(100)
            if b'bootloader' in response.lower():
                return True
                
        return False
    
    def flash_firmware(self, firmware_path):
        """Flash firmware via bootloader."""
        # Common bootloader protocols:
        # - YMODEM
        # - XMODEM
        # - Custom protocol
        
        with open(firmware_path, 'rb') as f:
            firmware = f.read()
            
        # Send using appropriate protocol
        if self.supports_ymodem():
            return self.ymodem_send(firmware)
        elif self.supports_xmodem():
            return self.xmodem_send(firmware)
        else:
            return self.raw_send(firmware)
```

### Procedure 3: SWD/JTAG Recovery

#### Connection Setup
```
Device Pins          Debugger Pins
-----------          -------------
SWDIO       <------> SWDIO
SWCLK       <------> SWCLK  
GND         <------> GND
VREF (3.3V) <------> VREF (optional)
RESET       <------> nRST (optional but recommended)
```

#### OpenOCD Recovery Script
```tcl
# recovery.cfg
source [find interface/stlink.cfg]
transport select swd

# QCC710 target configuration (estimated)
set CHIPNAME qcc710
set WORKAREASIZE 0x4000

source [find target/cortex_m.cfg]

# Reset configuration
reset_config srst_only srst_nogate

# Flash configuration
set FLASH_SIZE 0x80000  # 512KB estimated
set FLASH_BASE 0x00000000

# Recovery procedure
proc recover_device {} {
    # Halt the processor
    reset halt
    
    # Erase entire flash
    flash erase_sector 0 0 last
    
    # Program recovery bootloader
    flash write_image recovery/bootloader_minimal.bin 0x00000000
    
    # Verify programming
    flash verify_image recovery/bootloader_minimal.bin 0x00000000
    
    # Reset and run
    reset run
    
    echo "Recovery complete"
}

# Run recovery
init
recover_device
shutdown
```

#### Python-based Recovery
```python
# tools/swd_recovery.py
import pyocd
from pyocd.core.helpers import ConnectHelper
from pyocd.flash.file_programmer import FileProgrammer

async def recover_via_swd():
    """Recover device via SWD interface."""
    
    # Connect to device
    session = await ConnectHelper.session_with_chosen_probe(
        blocking=False,
        unique_id=None,
        target_override="cortex_m",  # Generic Cortex-M
    )
    
    try:
        with session:
            # Halt the CPU
            session.target.halt()
            
            # Mass erase flash
            session.target.mass_erase()
            
            # Program recovery bootloader
            programmer = FileProgrammer(session)
            await programmer.program(
                "recovery/bootloader_minimal.bin",
                base_address=0x00000000,
                chip_erase=False,
                trust_crc=False,
            )
            
            # Verify programming
            verify_ok = await programmer.verify(
                "recovery/bootloader_minimal.bin",
                base_address=0x00000000,
            )
            
            if verify_ok:
                # Reset and run
                session.target.reset_and_halt()
                session.target.resume()
                
                return True
            else:
                return False
                
    except Exception as e:
        print(f"Recovery failed: {e}")
        return False
```

### Procedure 4: Direct Flash Programming

#### Last Resort: External Flash Programmer
If debug interface is not working:

1. **Desolder Flash Chip**
   - Use hot air station carefully
   - Avoid damaging PCB
   - Note chip orientation

2. **Program with External Tool**
   ```bash
   # Using flashrom with CH341A programmer
   flashrom -p ch341a_spi -r factory_backup.bin
   flashrom -p ch341a_spi -w recovery_firmware.bin
   flashrom -p ch341a_spi -v recovery_firmware.bin
   ```

3. **Resolder Chip**
   - Clean pads
   - Apply flux
   - Reflow carefully

## Recovery Firmware Development

### Minimal Bootloader
```c
// recovery/bootloader_minimal.c
#include "hal/hal_gpio.h"
#include "hal/hal_uart.h"

// Absolute minimum functionality
void SystemInit(void) {
    // Minimal clock setup
    // Enable essential peripherals
}

int main(void) {
    // Initialize basic hardware
    hal_uart_init(115200);
    
    // Print recovery banner
    hal_uart_puts("\r\n=== SES-E300 Recovery Bootloader ===\r\n");
    hal_uart_puts("Version: 1.0.0\r\n");
    hal_uart_puts("Build: " __DATE__ " " __TIME__ "\r\n");
    hal_uart_puts("Type 'help' for commands\r\n");
    
    // Command loop
    while (1) {
        char cmd[64];
        
        hal_uart_puts("\r\nrecovery> ");
        hal_uart_gets(cmd, sizeof(cmd));
        
        process_command(cmd);
    }
    
    return 0;
}

void process_command(const char *cmd) {
    if (strcmp(cmd, "help") == 0) {
        hal_uart_puts("Available commands:\r\n");
        hal_uart_puts("  help      - This help text\r\n");
        hal_uart_puts("  info      - Show device information\r\n");
        hal_uart_puts("  flash     - Flash new firmware\r\n");
        hal_uart_puts("  erase     - Erase flash\r\n");
        hal_uart_puts("  reboot    - Reboot device\r\n");
    }
    // ... other commands
}
```

### Recovery Application
```c
// recovery/recovery_app.c
#include "drivers/drv_display.h"
#include "drivers/drv_ble.h"
#include "middleware/mw_logging.h"

// Recovery application with full diagnostics
int main(void) {
    LOG_INFO("Recovery application starting");
    
    // Initialize all subsystems
    bool display_ok = display_init() == DISPLAY_OK;
    bool ble_ok = ble_init() == BLE_OK;
    
    // Show recovery screen
    if (display_ok) {
        display_clear(DISPLAY_COLOR_WHITE);
        display_draw_string(10, 10, "RECOVERY MODE", &font_12x16, DISPLAY_COLOR_BLACK);
        display_draw_string(10, 30, "Display: OK", &font_8x12, DISPLAY_COLOR_BLACK);
        display_draw_string(10, 45, ble_ok ? "BLE: OK" : "BLE: FAILED", 
                           &font_8x12, ble_ok ? DISPLAY_COLOR_BLACK : DISPLAY_COLOR_RED);
        display_update();
    }
    
    // Run comprehensive diagnostics
    diagnostic_results_t results = run_diagnostics();
    
    LOG_INFO("Diagnostics complete:");
    LOG_INFO("  Display: %s", results.display_ok ? "OK" : "FAILED");
    LOG_INFO("  BLE: %s", results.ble_ok ? "OK" : "FAILED");
    LOG_INFO("  Flash: %s", results.flash_ok ? "OK" : "FAILED");
    LOG_INFO("  RAM: %s", results.ram_ok ? "OK" : "FAILED");
    
    // Offer recovery options
    if (results.display_ok) {
        show_recovery_menu(results);
    }
    
    return 0;
}
```

## Diagnostic Tools

### Hardware Diagnostics
```python
# tools/hardware_diagnostics.py
class HardwareDiagnostics:
    def __init__(self, debugger):
        self.debugger = debugger
        
    def test_ram(self):
        """Test RAM functionality."""
        tests = [
            self.test_ram_data_bus,
            self.test_ram_address_bus,
            self.test_ram_walking_ones,
            self.test_ram_walking_zeros,
        ]
        
        results = {}
        for test in tests:
            name = test.__name__
            try:
                results[name] = test()
            except Exception as e:
                results[name] = False
                print(f"RAM test {name} failed: {e}")
                
        return results
    
    def test_flash(self):
        """Test flash memory."""
        # Read flash ID
        flash_id = self.read_flash_id()
        
        # Test read/write
        test_pattern = b'\xAA\x55\xAA\x55'
        test_address = 0x00080000  # Configuration area
        
        # Write test pattern
        self.debugger.write_memory(test_address, test_pattern)
        
        # Read back
        read_data = self.debugger.read_memory(test_address, len(test_pattern))
        
        # Compare
        return read_data == test_pattern
    
    def test_peripherals(self):
        """Test peripheral functionality."""
        tests = {
            'GPIO': self.test_gpio,
            'SPI': self.test_spi,
            'I2C': self.test_i2c,
            'UART': self.test_uart,
        }
        
        results = {}
        for name, test in tests.items():
            try:
                results[name] = test()
            except Exception as e:
                results[name] = False
                print(f"Peripheral test {name} failed: {e}")
                
        return results
```

### Power Analysis
```python
# tools/power_analysis.py
class PowerAnalyzer:
    def __init__(self, serial_port):
        self.serial = serial.Serial(serial_port, 115200)
        
    def measure_power_states(self):
        """Measure power consumption in different states."""
        states = {
            'deep_sleep': self.measure_deep_sleep_current,
            'sleep': self.measure_sleep_current,
            'idle': self.measure_idle_current,
            'active': self.measure_active_current,
            'display_update': self.measure_display_update_current,
            'ble_transmit': self.measure_ble_transmit_current,
        }
        
        measurements = {}
        for name, measurement_func in states.items():
            current_ua = measurement_func()
            measurements[name] = {
                'current_ua': current_ua,
                'power_uw': current_ua * 3.0 / 1000,  # Assuming 3V
            }
            
        return measurements
    
    def estimate_battery_life(self, measurements, battery_mah=1000):
        """Estimate battery life based on usage profile."""
        # Typical usage profile (percent of time in each state)
        profile = {
            'deep_sleep': 0.90,   # 90% of time
            'sleep': 0.05,        # 5% of time
            'idle': 0.03,         # 3% of time
            'active': 0.015,      # 1.5% of time
            'display_update': 0.004,  # 0.4% of time
            'ble_transmit': 0.001,    # 0.1% of time
        }
        
        # Calculate average current
        avg_current_ua = 0
        for state, percentage in profile.items():
            avg_current_ua += measurements[state]['current_ua'] * percentage
            
        # Calculate battery life
        battery_life_hours = (battery_mah * 1000) / avg_current_ua
        
        return {
            'average_current_ua': avg_current_ua,
            'battery_life_hours': battery_life_hours,
            'battery_life_days': battery_life_hours / 24,
        }
```

## Prevention Strategies

### Safe Development Practices

#### 1. Always Backup Before Flashing
```python
def safe_flash_procedure(debugger, new_firmware):
    """Safe flashing procedure with backup and verification."""
    
    # 1. Read current firmware
    backup = debugger.read_flash(0x00000000, FLASH_SIZE)
    
    # 2. Save backup with timestamp
    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    backup_filename = f"backup_{timestamp}.bin"
    save_backup(backup, backup_filename)
    
    # 3. Verify backup
    if not verify_backup(backup_filename):
        raise Exception("Backup verification failed")
    
    # 4. Flash new firmware
    debugger.write_flash(0x00000000, new_firmware)
    
    # 5. Verify flash
    if not debugger.verify_flash(0x00000000, new_firmware):
        # 6. Restore backup if verification fails
        debugger.write_flash(0x00000000, backup)
        raise Exception("Flash verification failed, restored backup")
    
    return True
```

#### 2. Use Watchdog Timer
```c
// Enable watchdog for recovery
void enable_watchdog(void) {
    IWDG->KR = 0x5555;  // Enable access
    IWDG->PR = 4;       // Prescaler: 256
    IWDG->RLR = 1250;   // Reload: ~1 second
    IWDG->KR = 0xAAAA;  // Reload
    IWDG->KR = 0xCCCC;  // Start
}

// Refresh watchdog in main loop
void refresh_watchdog(void) {
    IWDG->KR = 0xAAAA;
}

// Watchdog interrupt handler (if supported)
void WWDG_IRQHandler(void) {
    // Attempt graceful recovery
    attempt_software_recovery();
    
    // Clear interrupt
    WWDG->SR = 0;
}
```

#### 3. Implement Fallback Mechanism
```c
// Dual bank flash with fallback
typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t crc32;
    uint32_t flags;
} firmware_header_t;

// Check if firmware is valid
bool is_firmware_valid(uint32_t base_address) {
    firmware_header_t *header = (firmware_header_t*)base_address;
    
    if (header->magic != FIRMWARE_MAGIC) {
        return false;
    }
    
    // Calculate CRC of firmware
    uint32_t calculated_crc = calculate_crc(
        base_address + sizeof(firmware_header_t),
        FIRMWARE_SIZE - sizeof(firmware_header_t)
    );
    
    return calculated_crc == header->crc32;
}

// Bootloader with fallback
void bootloader_main(void) {
    // Check primary firmware
    if (is_firmware_valid(PRIMARY_FIRMWARE_ADDRESS)) {
        jump_to_firmware(PRIMARY_FIRMWARE_ADDRESS);
    }
    // Check secondary firmware
    else if (is_firmware_valid(SECONDARY_FIRMWARE_ADDRESS)) {
        jump_to_firmware(SECONDARY_FIRMWARE_ADDRESS);
    }
    // Enter recovery mode
    else {
        enter_recovery_mode();
    }
}
```

### Testing Before Deployment

#### 1. Hardware-in-the-Loop Testing
```python
def hardware_test_suite(device):
    """Comprehensive hardware test suite."""
    
    tests = [
        ("Display Test", test_display_functionality),
        ("BLE Test", test_ble_functionality),
        ("Flash Test", test_flash_integrity),
        ("Power Test", test_power_consumption),
        ("Button Test", test_button_functionality),
        ("Temperature Test", test_temperature_sensor),
    ]
    
    results = {}
    for test_name, test_func in tests:
        try:
            results[test_name] = test_func(device)
            print(f"✓ {test_name}: PASSED")
        except Exception as e:
            results[test_name] = False
            print(f"✗ {test_name}: FAILED - {e}")
    
    return results
```

#### 2. Firmware Validation
```python
def validate_firmware(firmware_path):
    """Validate firmware before flashing."""
    
    with open(firmware_path, 'rb') as f:
        firmware = f.read()
    
    checks = [
        ("Size Check", len(firmware) <= FLASH_SIZE),
        ("Header Check", verify_firmware_header(firmware)),
        ("CRC Check", verify_firmware_crc(firmware)),
        ("Vector Table Check", verify_vector_table(firmware)),
        ("Stack Pointer Check", verify_stack_pointer(firmware)),
    ]
    
    for check_name, check_result in checks:
        if not check_result:
            raise ValidationError(f"{check_name} failed")
    
    return True
```

## Emergency Contacts

### When All Else Fails

#### 1. Community Support
- **GitHub Issues:** [SES-imagotag Issues](https://github.com/Night-Traders-Dev/SES-imagotag/issues)
- **Discussion Forum:** [GitHub Discussions](https://github.com/Night-Traders-Dev/SES-imagotag/discussions)
- **Documentation:** Check [docs/](../docs/) for updates

#### 2. Manufacturer Support
- **SES-imagotag:** Manufacturer contact (for hardware issues)
- **Qualcomm:** QCC710 documentation requests
- **Component Suppliers:** For replacement parts

#### 3. Professional Services
- **Electronics Repair:** For physical damage
- **PCB Re-work:** For soldering issues
- **Component-level Repair:** For complex failures

## Legal and Safety Considerations

### Warranty Implications
- **Modification voids warranty** - Be aware that modifying firmware may void manufacturer warranty
- **Own risk** - Recovery attempts are at your own risk
- **No liability** - The project maintainers are not liable for damage

### Safety Precautions
1. **Electrical Safety**
   - Use proper grounding
   - Avoid high voltages
   - Use current-limited power supplies

2. **Chemical Safety**
   - Use fume extraction when soldering
   - Handle chemicals properly
   - Dispose of waste appropriately

3. **Fire Safety**
   - Have fire extinguisher nearby
   - Monitor temperatures
   - Don't leave devices unattended while powered

### Responsible Disclosure
If you discover:
- Security vulnerabilities
- Safety issues
- Design flaws

Please report responsibly through appropriate channels.

## Documentation Updates

As recovery procedures are tested and refined:

1. **Update this document** with new findings
2. **Add new recovery methods** that prove effective
3. **Document failure modes** and their solutions
4. **Share successful recoveries** with the community

---

*Recovery is an art as much as a science. Patience, careful documentation, and methodical testing are key to successful device recovery. Always work safely and responsibly.*