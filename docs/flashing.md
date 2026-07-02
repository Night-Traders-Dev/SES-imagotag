# Firmware Flashing and Recovery

## Overview

This document covers firmware flashing procedures, recovery methods, and tools for the SES-imagotag E300 device. Proper flashing procedures are critical to avoid bricking the device.

## Hardware Interfaces

### Debug/Programming Interface

The QCC710 SoC likely supports standard ARM debugging interfaces:

#### 1. **Serial Wire Debug (SWD)**
- **SWDIO** - Serial data input/output
- **SWCLK** - Serial clock
- **RESET** - System reset (optional but recommended)
- **VREF** - Reference voltage (typically 3.3V)
- **GND** - Ground

#### 2. **UART Bootloader**
- **TX** - Transmit data from device
- **RX** - Receive data to device
- **BOOT** - Boot mode selection pin
- **RESET** - Reset control

#### 3. **Test Points**
- May include additional test points for factory programming
- Voltage measurement points
- Signal probing points

### Expected Connector Types

#### **Tag-Connect Style** (Most Likely)
- 6-pin or 10-pin compact connector
- Spring-loaded pogo pins
- No soldering required

#### **JTAG/SWD Header** (Possible)
- Standard 10-pin or 20-pin ARM JTAG header
- Requires soldering or clip connector

#### **Test Pad Array** (Possible)
- Bare test pads on PCB
- Requires pogo pin adapter or micro-grippers

## Flashing Methods

### Method 1: SWD with OpenOCD

#### Requirements
- **Hardware:** ST-Link, J-Link, or compatible debugger
- **Software:** OpenOCD, arm-none-eabi-gdb
- **Connection:** SWD interface connected

#### OpenOCD Configuration
```tcl
# openocd.cfg for QCC710 (estimated)
source [find interface/stlink.cfg]
transport select swd

# QCC710 target configuration (parameters estimated)
set CHIPNAME qcc710
source [find target/cortex_m.cfg]

# Reset configuration
reset_config srst_only srst_nogate
```

#### Flashing Procedure
```bash
# 1. Connect debugger to device
# 2. Start OpenOCD
openocd -f openocd.cfg

# 3. In another terminal, connect with GDB
arm-none-eabi-gdb firmware.elf

# 4. In GDB:
target remote localhost:3333
monitor reset halt
load
monitor reset run
detach
quit
```

### Method 2: UART Bootloader

#### Boot Mode Selection
To enter bootloader mode:
1. Hold BOOT pin high during reset
2. Release BOOT pin after reset
3. Device enters bootloader mode

#### Communication Protocol
Typical bootloader protocols:
- **YMODEM** - Common for serial bootloaders
- **XMODEM** - Simpler alternative
- **Custom Protocol** - Vendor-specific

#### Flashing via Serial
```bash
# Using pySerial and custom tools
python tools/flash_uploader.py \
    --port /dev/ttyUSB0 \
    --baud 115200 \
    --image firmware.bin \
    --boot-pin 17  # GPIO pin for BOOT control
```

### Method 3: BLE OTA Updates

#### Over-the-Air Update Service
If factory firmware supports OTA:
```c
// Custom OTA service (to be discovered)
typedef struct {
    uuid_t ota_service_uuid;
    characteristic_t firmware_data;
    characteristic_t firmware_control;
    characteristic_t firmware_status;
} ota_service_t;
```

#### OTA Procedure
1. Establish BLE connection
2. Enable OTA service notifications
3. Send firmware in chunks
4. Verify checksums
5. Trigger firmware update
6. Wait for device reboot

## Recovery Procedures

### Scenario 1: Corrupted Firmware

#### Symptoms
- Device doesn't boot
- No BLE advertisement
- No display activity

#### Recovery Steps
1. **Enter Recovery Mode**
   - Hold specific button combination during power-on
   - Or force bootloader via hardware pins

2. **Flash Recovery Firmware**
   - Use SWD interface
   - Flash minimal bootloader
   - Then flash full firmware

3. **Verify Recovery**
   - Check basic functionality
   - Test display and BLE

### Scenario 2: Bricked Bootloader

#### Symptoms
- No response to debug interface
- Cannot enter bootloader mode
- Device appears completely dead

#### Recovery Steps (Advanced)
1. **Direct Flash Programming**
   - May require removing flash chip
   - Use external programmer (CH341A, TL866, etc.)
   - Program flash directly

2. **Factory Recovery**
   - Use factory test points
   - May require proprietary tools
   - Last resort option

### Scenario 3: Power Issues

#### Symptoms
- Device resets randomly
- Cannot maintain connection
- Erratic behavior

#### Recovery Steps
1. **Check Battery**
   - Replace with fresh CR2477
   - Verify voltage > 2.8V

2. **Power Supply Debug**
   - Measure current consumption
   - Check for shorts
   - Verify regulator outputs

## Flash Memory Layout

### Estimated Layout (512KB Flash)
```
0x00000000 - 0x0000FFFF: Bootloader (64KB)
0x00010000 - 0x0007FFFF: Application Firmware (448KB)
0x00080000 - 0x000BFFFF: Configuration Data (256KB)
0x000C0000 - 0x000FFFFF: Factory Data/Recovery (256KB)
```

### Bootloader Regions
```c
typedef struct {
    uint32_t magic;          // Bootloader magic number
    uint32_t version;        // Bootloader version
    uint32_t app_address;    // Application start address
    uint32_t app_size;       // Application size
    uint32_t app_crc;        // Application CRC32
    uint32_t flags;          // Configuration flags
} bootloader_header_t;
```

### Application Regions
```c
typedef struct {
    uint32_t magic;          // Firmware magic number
    uint32_t version;        // Firmware version
    uint32_t entry_point;    // Reset vector address
    uint32_t stack_pointer;  // Initial stack pointer
    uint32_t text_size;      // .text section size
    uint32_t data_size;      // .data section size
    uint32_t bss_size;       // .bss section size
    uint32_t crc;            // Whole image CRC32
} firmware_header_t;
```

## Safety Considerations

### Electrical Safety
1. **Static Protection**
   - Use grounded wrist strap
   - Work on anti-static mat
   - Handle components carefully

2. **Power Sequencing**
   - Apply power before connecting debugger
   - Follow correct voltage levels
   - Avoid back-powering through debug pins

3. **Short Protection**
   - Check for shorts before powering
   - Use current-limited power supply
   - Monitor temperature during flashing

### Data Safety
1. **Backup First**
   - Always read existing firmware before writing
   - Save multiple copies of backup
   - Verify backup integrity

2. **Verification**
   - Verify flash after programming
   - Check CRCs and checksums
   - Test functionality incrementally

3. **Recovery Planning**
   - Have recovery plan before starting
   - Know how to restore factory state
   - Keep recovery tools ready

## Tools

### Hardware Tools
#### Essential
- **Debug Probe:** ST-Link V2, J-Link EDU, Black Magic Probe
- **Serial Adapter:** FTDI FT232, CP2102, CH340
- **Multimeter:** For continuity and voltage checks
- **Pogo Pins/Test Clips:** For connecting to test points

#### Advanced
- **Logic Analyzer:** Saleae, DSLogic
- **Oscilloscope:** For signal integrity checks
- **External Flash Programmer:** CH341A, TL866
- **Thermal Camera:** For detecting overheating

### Software Tools
#### Flashing Tools
- **OpenOCD:** For SWD/JTAG programming
- **pyOCD:** Python-based debugging
- **Segger J-Flash:** For J-Link users
- **st-flash:** For ST-Link command line

#### Development Tools
- **arm-none-eabi-gcc:** ARM toolchain
- **GDB:** GNU Debugger
- **Make/CMake:** Build system
- **Python Tools:** Custom flashing scripts

#### Analysis Tools
- **binwalk:** Firmware analysis
- **hexdump/xxd:** Binary inspection
- **CRC Calculator:** Checksum verification
- **Diff Tools:** Compare firmware versions

## Python Flashing Tools

### `tools/flash_backup.py`
```python
#!/usr/bin/env python3
"""
Backup firmware from device via debug interface.
"""
import argparse
import struct
import hashlib
from typing import Optional

class FlashBackup:
    def __init__(self, interface: str = "swd"):
        self.interface = interface
        self.connection = None
        
    def connect(self) -> bool:
        """Connect to device via specified interface."""
        # Implementation depends on interface
        pass
        
    def read_flash(self, address: int, size: int) -> bytes:
        """Read flash memory from device."""
        # Implementation
        pass
        
    def save_backup(self, filename: str, data: bytes) -> None:
        """Save backup to file with metadata."""
        with open(filename, 'wb') as f:
            # Write header
            header = struct.pack('<8sIIQ',
                                 b'SESBACKUP',
                                 len(data),
                                 self.crc32(data),
                                 int(time.time()))
            f.write(header)
            f.write(data)
            
    def crc32(self, data: bytes) -> int:
        """Calculate CRC32 of data."""
        import zlib
        return zlib.crc32(data) & 0xffffffff
```

### `tools/flash_restore.py`
```python
#!/usr/bin/env python3
"""
Restore firmware to device via debug interface.
"""
import argparse
import struct
import time

class FlashRestore:
    def __init__(self, interface: str = "swd"):
        self.interface = interface
        
    def restore(self, filename: str, verify: bool = True) -> bool:
        """Restore firmware from backup file."""
        # Read backup
        with open(filename, 'rb') as f:
            header = f.read(24)
            magic, size, expected_crc, timestamp = struct.unpack('<8sIIQ', header)
            
            if magic != b'SESBACKUP':
                raise ValueError("Invalid backup file format")
                
            data = f.read(size)
            
        # Verify checksum
        actual_crc = self.crc32(data)
        if actual_crc != expected_crc:
            print(f"Warning: Checksum mismatch: {actual_crc:#x} != {expected_crc:#x}")
            if not self.confirm("Continue anyway?"):
                return False
                
        # Program flash
        self.program_flash(0x00000000, data)
        
        # Verify if requested
        if verify:
            return self.verify_flash(0x00000000, data)
            
        return True
```

### `tools/firmware_packer.py`
```python
#!/usr/bin/env python3
"""
Pack firmware image with proper headers and metadata.
"""
import struct
import zlib
from dataclasses import dataclass
from typing import List

@dataclass
class FirmwareSection:
    name: str
    address: int
    data: bytes
    flags: int = 0
    
class FirmwarePacker:
    MAGIC = b'SESFWIMG'
    VERSION = 1
    
    def pack(self, sections: List[FirmwareSection], 
             entry_point: int, stack_pointer: int) -> bytes:
        """Pack firmware sections into complete image."""
        
        # Build section table
        section_data = bytearray()
        section_table = bytearray()
        
        for section in sections:
            # Add to section table
            table_entry = struct.pack('<16sIII',
                                      section.name.encode('ascii').ljust(16, b'\0'),
                                      section.address,
                                      len(section.data),
                                      section.flags)
            section_table.extend(table_entry)
            
            # Add section data (aligned to 4 bytes)
            section_data.extend(section.data)
            padding = (4 - len(section.data) % 4) % 4
            section_data.extend(b'\0' * padding)
            
        # Build header
        header = struct.pack('<8sIIIII',
                             self.MAGIC,
                             self.VERSION,
                             entry_point,
                             stack_pointer,
                             len(sections),
                             len(section_data))
                             
        # Calculate CRC (excluding CRC field itself)
        image = header + section_table + section_data
        crc = zlib.crc32(image) & 0xffffffff
        
        # Final image with CRC
        final_header = header[:16] + struct.pack('<I', crc) + header[20:]
        return final_header + section_table + section_data
```

## Step-by-Step Flashing Guide

### Preparation
1. **Gather Tools**
   - Debug probe (ST-Link/J-Link)
   - Serial adapter (if using UART)
   - Connection cables
   - Computer with development tools

2. **Prepare Software**
   ```bash
   # Install required tools
   sudo apt-get install openocd gdb-multiarch
   pip install -r requirements.txt
   
   # Build firmware
   mkdir build && cd build
   cmake ..
   make
   ```

3. **Identify Connection Points**
   - Locate debug connector on PCB
   - Identify pinout (SWD, UART, power, ground)
   - Prepare connection cables

### Basic SWD Flashing
1. **Connect Hardware**
   ```
   Device       Debugger
   ------       --------
   SWDIO   ->   SWDIO
   SWCLK   ->   SWCLK  
   GND     ->   GND
   3.3V    ->   VREF (optional)
   ```

2. **Create OpenOCD Configuration**
   ```tcl
   # qcc710.cfg
   source [find interface/stlink.cfg]
   transport select swd
   
   set CHIPNAME qcc710
   set WORKAREASIZE 0x4000
   
   source [find target/cortex_m.cfg]
   
   reset_config srst_only
   ```

3. **Flash Firmware**
   ```bash
   # Start OpenOCD
   openocd -f qcc710.cfg -c "program firmware.bin verify reset exit"
   
   # Or use GDB
   arm-none-eabi-gdb -ex "target remote localhost:3333" \
                     -ex "monitor reset halt" \
                     -ex "load" \
                     -ex "monitor reset run" \
                     firmware.elf
   ```

### UART Bootloader Flashing
1. **Enter Bootloader Mode**
   - Hold BOOT pin high
   - Pulse RESET pin
   - Release BOOT pin

2. **Connect Serial**
   ```bash
   # Check for device
   ls /dev/ttyUSB*
   
   # Connect with minicom/picocom
   picocom -b 115200 /dev/ttyUSB0
   ```

3. **Upload Firmware**
   ```bash
   # Using custom tool
   python tools/flash_uploader.py \
       --port /dev/ttyUSB0 \
       --baud 115200 \
       --image firmware.bin
   ```

## Troubleshooting

### Common Issues

#### 1. No Device Detected
**Symptoms:** OpenOCD cannot connect, "No device found"
**Solutions:**
- Check cable connections
- Verify power to device
- Try different debug probe
- Check for shorts on debug pins

#### 2. Flash Verification Failed
**Symptoms:** "verify failed" error
**Solutions:**
- Reduce flash speed in OpenOCD config
- Add delay between writes
- Check power supply stability
- Try different flash algorithm

#### 3. Device Resets During Flash
**Symptoms:** Intermittent connection loss
**Solutions:**
- Add external power supply
- Check battery voltage
- Add decoupling capacitors
- Use shorter cables

#### 4. Bootloader Won't Start
**Symptoms:** No serial output, won't accept commands
**Solutions:**
- Verify BOOT pin timing
- Check reset circuit
- Try different baud rates
- Use logic analyzer to debug signals

### Debug Techniques

#### Signal Probing
1. **Check Clock Signal**
   - SWCLK should have clean square wave
   - Frequency typically 1-4MHz

2. **Check Data Signal**
   - SWDIO should show activity
   - Use logic analyzer to decode protocol

3. **Check Power**
   - 3.3V stable during operation
   - No drop during flash operations

#### Software Debugging
```bash
# Enable verbose logging in OpenOCD
openocd -f qcc710.cfg -d3

# Use GDB to examine memory
(gdb) x/16x 0x00000000  # Examine start of flash
(gdb) info reg           # Show registers
(gdb) monitor mdw 0x20000000 16  # Dump memory via OpenOCD
```

## Factory Recovery

### Last Resort Options

#### 1. Direct Flash Chip Programming
- Remove flash chip from PCB
- Program with external programmer
- Re-solder chip

#### 2. Factory Test Mode
- May require specific button sequence
- Could restore factory firmware
- Documentation likely proprietary

#### 3. Contact Manufacturer
- For severe hardware issues
- May provide recovery tools
- Warranty implications

### Creating Recovery Media
```python
# tools/create_recovery.py
def create_recovery_image():
    """Create recovery image with minimal functionality."""
    # Minimal bootloader
    bootloader = create_minimal_bootloader()
    
    # Recovery application
    recovery_app = create_recovery_app()
    
    # Factory reset tool
    reset_tool = create_factory_reset()
    
    # Combine into recovery image
    image = pack_recovery(bootloader, recovery_app, reset_tool)
    
    return image
```

## Best Practices

### Before Flashing
1. **Always Backup** existing firmware
2. **Verify Tools** are working properly
3. **Test Connections** before applying power
4. **Read Documentation** for specific device

### During Flashing
1. **Monitor Progress** visually and with tools
2. **Check Temperatures** of device and debugger
3. **Verify Each Step** before proceeding
4. **Have Recovery Plan** ready

### After Flashing
1. **Verify Flash** with readback and CRC
2. **Test Basic Functions** immediately
3. **Document Process** for future reference
4. **Share Findings** with community

## Legal and Ethical Considerations

### Proprietary Firmware
- **Do not distribute** factory firmware binaries
- **Respect copyright** and intellectual property
- **Use for research** and interoperability only

### Safety
- **Follow regulations** for radio devices
- **Ensure compliance** with local laws
- **Avoid causing** interference with other devices

### Responsible Disclosure
- **Report vulnerabilities** to manufacturer
- **Share findings** responsibly
- **Help improve** security for all users

---

*This document will be updated as flashing methods are tested and verified on actual hardware.*