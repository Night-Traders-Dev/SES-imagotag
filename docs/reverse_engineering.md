# Reverse Engineering Workflow

## Overview

This document outlines a systematic approach to reverse engineering the SES-imagotag E300 electronic shelf label. The goal is to understand the hardware and firmware without causing permanent damage, enabling the development of open firmware and tools.

## Ethical Framework

### Principles
1. **Ownership** - Only reverse engineer devices you own
2. **Transparency** - Document methods and findings openly
3. **Responsibility** - Avoid actions that could harm others
4. **Education** - Share knowledge to benefit the community
5. **Compliance** - Follow applicable laws and regulations

### Scope
- **Allowed:** Analysis, documentation, interoperability development
- **Prohibited:** Circumventing DRM for piracy, creating malicious tools
- **Borderline:** Factory firmware analysis (for interoperability only)

## Safety First

### Electrical Safety
1. **Static Protection**
   - Use anti-static wrist strap
   - Work on grounded surface
   - Handle components carefully

2. **Power Safety**
   - Use current-limited power supply
   - Monitor temperatures
   - Have fire extinguisher nearby

3. **Chemical Safety** (if desoldering)
   - Use fume extraction
   - Follow MSDS guidelines
   - Proper storage and disposal

### Personal Safety
- **Eye Protection:** Safety glasses for soldering
- **Ventilation:** Fume extraction for soldering
- **Tool Safety:** Proper use of cutting/prying tools
- **First Aid:** Have basic first aid kit available

## Tools and Equipment

### Essential Tools
#### Hardware
- **Multimeter:** Auto-ranging digital multimeter
- **Soldering Iron:** Temperature controlled, fine tip
- **Tweezers:** Fine-point for component handling
- **Screwdrivers:** Various sizes including Torx
- **Magnification:** Magnifying glass or microscope

#### Software
- **BLE Tools:** Python tools in this repository
- **Protocol Analyzers:** Wireshark, PulseView
- **Binary Analysis:** binwalk, hexdump, radare2/Ghidra
- **Documentation:** Note-taking software, camera

### Advanced Tools
#### Hardware
- **Logic Analyzer:** 8+ channels, 50MHz+
- **Oscilloscope:** 100MHz+, 2+ channels
- **Thermal Camera:** For heat pattern analysis
- **JTAG/SWD Debugger:** ST-Link, J-Link, Black Magic Probe
- **BLE Sniffer:** nRF Sniffer, Ubertooth, Ellisys

#### Software
- **PCB Analysis:** KiCad for schematic recreation
- **Firmware Analysis:** IDA Pro, Ghidra, Binary Ninja
- **Signal Analysis:** MATLAB, Python with SciPy
- **Data Visualization:** Python matplotlib, plotly

## Workflow Overview

### Phase 1: External Analysis (Non-Invasive)
```
1. Documentation → 2. Functional Testing → 3. Protocol Capture → 4. Power Analysis
```

### Phase 2: Internal Analysis (Minimally Invasive)
```
1. Disassembly → 2. Visual Inspection → 3. Component Identification → 4. Signal Probing
```

### Phase 3: Detailed Analysis (Invasive if Needed)
```
1. PCB Analysis → 2. Firmware Extraction → 3. Register Mapping → 4. Driver Development
```

## Phase 1: External Analysis

### Step 1: Documentation
**Goal:** Create comprehensive baseline documentation

#### Physical Documentation
1. **Photographs**
   - Device front, back, sides
   - Labels and markings
   - Serial numbers
   - Any visible connectors

2. **Measurements**
   - Physical dimensions
   - Weight (with/without battery)
   - Display active area
   - Button positions

3. **Labels and Markings**
   - Model numbers
   - Regulatory markings
   - Manufacturer information
   - Date codes

#### Functional Documentation
1. **Factory Behavior**
   - Power-up sequence
   - Display patterns
   - LED indicators (if any)
   - Button functions

2. **BLE Behavior**
   - Advertisement intervals
   - Device name
   - Connectability
   - RSSI strength

### Step 2: Functional Testing
**Goal:** Understand normal operation before modification

#### Power Analysis
```python
# tools/power_analyzer.py
def measure_power_consumption():
    """Measure current consumption in different states."""
    states = {
        'sleep': measure_sleep_current(),
        'advertising': measure_advertising_current(),
        'connected': measure_connected_current(),
        'display_update': measure_display_update_current(),
    }
    return states
```

#### Display Testing
1. **Update Patterns**
   - Full refresh timing
   - Partial refresh capability
   - Image retention
   - Ghosting behavior

2. **Test Patterns**
   - All black
   - All white  
   - Checkerboard
   - Horizontal/vertical lines
   - Text rendering

#### BLE Testing
```python
# tools/ble_characterizer.py
def characterize_ble_behavior():
    """Characterize BLE behavior of factory firmware."""
    # Scan for advertisements
    advertisements = scan_advertisements()
    
    # Connect and explore services
    if advertisements:
        device = connect_to_device(advertisements[0])
        services = discover_services(device)
        
        # Document everything
        document_services(services)
        document_characteristics(services)
        document_descriptors(services)
    
    return services
```

### Step 3: Protocol Capture
**Goal:** Record all communication for analysis

#### BLE Protocol Capture
```python
# tools/protocol_logger.py
def capture_ble_session(mac_address: str, duration: int = 300):
    """Capture complete BLE communication session."""
    session = {
        'device': mac_address,
        'start_time': time.time(),
        'packets': [],
        'metadata': {}
    }
    
    # Connect and enable notifications
    device = connect(mac_address)
    
    # Log all communication
    def packet_callback(packet):
        session['packets'].append({
            'timestamp': time.time(),
            'direction': packet.direction,
            'service': packet.service_uuid,
            'characteristic': packet.char_uuid,
            'data': packet.data.hex(),
            'raw': packet.data
        })
    
    device.set_packet_callback(packet_callback)
    
    # Wait for duration
    time.sleep(duration)
    
    return session
```

#### Factory App Analysis
1. **Mobile App Observation**
   - Install factory app (if available)
   - Capture network traffic
   - Document user interface
   - Note feature set

2. **Communication Patterns**
   - Connection establishment
   - Authentication process
   - Data transfer methods
   - Error handling

### Step 4: Power Analysis
**Goal:** Understand power consumption patterns

#### Current Measurement Setup
```
Battery+ ───[Multimeter]─── Device+
                 │
              [Shunt]
                 │
              Ground
```

#### Measurement Points
1. **Baseline Currents**
   - Deep sleep (if achievable)
   - Advertising only
   - Connected idle
   - Display update

2. **Event-Triggered Measurements**
   - Button press
   - BLE data transfer
   - Display refresh
   - Temperature changes

## Phase 2: Internal Analysis

### Step 1: Disassembly
**Goal:** Open device without causing damage

#### Preparation
1. **Documentation**
   - Photograph each step
   - Note screw locations
   - Document connector types

2. **Tools**
   - Plastic opening tools
   - Appropriate screwdrivers
   - Tweezers for small parts
   - Container for screws

#### Procedure
```python
# Record disassembly process
disassembly_log = {
    'step_1': {
        'action': 'Remove adhesive backing',
        'tools': ['heat gun', 'plastic spudger'],
        'notes': 'Apply gentle heat to soften adhesive',
        'photos': ['back_removed.jpg'],
        'risks': 'May damage plastic case'
    },
    'step_2': {
        'action': 'Remove screws',
        'tools': ['Torx T5', 'magnetic mat'],
        'notes': '6 screws found, 2 different lengths',
        'photos': ['screw_locations.jpg'],
        'risks': 'Stripping screw heads'
    },
    # ... continue for each step
}
```

### Step 2: Visual Inspection
**Goal:** Identify components and layout

#### PCB Analysis
1. **Component Identification**
   - SoC (QCC710 marking)
   - Display controller
   - Flash memory
   - Power management ICs
   - Passive components

2. **Trace Following**
   - Display interface traces
   - Debug connector traces
   - Power distribution
   - Antenna routing

3. **Test Point Identification**
   - Labeled test points
   - Unpopulated component pads
   - Via arrays

#### Photography Guidelines
1. **Macro Photos**
   - Component markings
   - Trace patterns
   - Solder joints

2. **Reference Scale**
   - Include ruler in photos
   - Consistent lighting
   - Multiple angles

3. **Documentation**
   - Annotate important features
   - Create component map
   - Note any damage

### Step 3: Component Identification
**Goal:** Determine component specifications

#### IC Identification
1. **Marking Lookup**
   - Use online databases
   - Cross-reference with similar devices
   - Contact manufacturers if needed

2. **Pinout Analysis**
   - Count pins
   - Note package type
   - Identify power pins

#### Example Component Log
```python
components = {
    'u1': {
        'marking': 'QCC710',
        'package': 'QFN-48',
        'function': 'BLE SoC',
        'datasheet': 'qualcomm.com/qcc710',
        'notes': 'Main processor and BLE radio'
    },
    'u2': {
        'marking': 'MX25L3206E',
        'package': 'SOIC-8',
        'function': '32Mbit SPI Flash',
        'datasheet': 'macronix.com/MX25L3206E',
        'notes': 'Firmware storage'
    },
    'u3': {
        'marking': 'TBD',
        'package': 'QFN-24',
        'function': 'Display controller',
        'datasheet': 'Unknown',
        'notes': 'E-Ink driver, needs identification'
    }
}
```

### Step 4: Signal Probing
**Goal:** Identify interface types and signals

#### Non-Invasive Probing
1. **Test Point Access**
   - Use fine probes
   - Secure connections
   - Avoid short circuits

2. **Signal Identification**
   - Clock signals (SPI SCK, I2C SCL)
   - Data signals (SPI MOSI/MISO, I2C SDA)
   - Control signals (CS, DC, RESET)
   - Status signals (BUSY, READY)

#### Probing Procedure
```python
def probe_display_interface():
    """Probe display connector for interface type."""
    
    signals = {}
    
    # Check for SPI-like signals
    if has_regular_clock_and_data():
        signals['type'] = 'SPI'
        signals['sck'] = find_clock_pin()
        signals['mosi'] = find_data_out_pin()
        signals['cs'] = find_chip_select()
        signals['dc'] = find_data_command()
        
    # Check for I2C-like signals  
    elif has_open_drain_with_pullups():
        signals['type'] = 'I2C'
        signals['scl'] = find_clock_pin()
        signals['sda'] = find_data_pin()
        
    return signals
```

## Phase 3: Detailed Analysis

### Step 1: PCB Analysis
**Goal:** Create schematic and understand circuit

#### Trace Following
1. **Continuity Testing**
   - Map connector pins to components
   - Identify power rails
   - Find ground connections

2. **Schematic Recreation**
   - Use KiCad or similar
   - Create component symbols
   - Document connections

#### Example Schematic Notes
```
Display Connector J1:
Pin 1: VDD_3V3 (to display power switch)
Pin 2: GND
Pin 3: DISP_SCK (to U3 pin 12)
Pin 4: DISP_MOSI (to U3 pin 13)
Pin 5: DISP_CS (to U3 pin 14)
Pin 6: DISP_DC (to U3 pin 15)
Pin 7: DISP_RESET (to U3 pin 16)
Pin 8: DISP_BUSY (from U3 pin 17)
```

### Step 2: Firmware Extraction
**Goal:** Read factory firmware for analysis

#### Extraction Methods
1. **Debug Interface**
   - Use SWD/JTAG if available
   - Read flash memory contents
   - Dump to file for analysis

2. **Flash Chip Reading**
   - Desolder flash chip (last resort)
   - Use external programmer
   - Read and verify contents

#### Extraction Procedure
```python
def extract_firmware_via_swd():
    """Extract firmware via SWD debug interface."""
    
    # Connect to device
    debugger = connect_debugger()
    
    # Identify flash memory
    flash_info = identify_flash_memory(debugger)
    
    # Read flash contents
    firmware = bytearray()
    for address in range(flash_info['start'], flash_info['end'], 1024):
        chunk = debugger.read_memory(address, 1024)
        firmware.extend(chunk)
        
        # Progress reporting
        progress = (address - flash_info['start']) / flash_info['size']
        print(f"Reading: {progress:.1%}")
    
    # Save to file
    with open('factory_firmware.bin', 'wb') as f:
        f.write(firmware)
    
    # Calculate checksum
    checksum = calculate_checksum(firmware)
    print(f"Firmware extracted: {len(firmware)} bytes, CRC32: {checksum:#x}")
    
    return firmware
```

### Step 3: Firmware Analysis
**Goal:** Understand firmware structure and functionality

#### Binary Analysis
1. **File Structure**
   - Identify sections (.text, .data, .rodata)
   - Find strings and symbols
   - Locate interrupt vectors

2. **Code Analysis**
   - Disassemble critical functions
   - Identify hardware initialization
   - Find BLE service implementations

#### Analysis Tools
```bash
# Using binwalk for initial analysis
binwalk factory_firmware.bin

# Extract firmware sections
binwalk -e factory_firmware.bin

# Search for strings
strings factory_firmware.bin | grep -i "ses\|imagotag\|ble\|display"

# Disassemble with Ghidra/IDA
# (Requires manual analysis in GUI tools)
```

### Step 4: Register Mapping
**Goal:** Map peripheral registers for driver development

#### Register Discovery
1. **Pattern Recognition**
   - Look for memory-mapped I/O patterns
   - Identify register read/write sequences
   - Map to known peripheral types

2. **Experimental Mapping**
   - Write to suspected registers
   - Observe hardware behavior
   - Document effects

#### Register Map Example
```python
# Suspected display controller registers
display_registers = {
    0x40000000: {
        'name': 'DISPLAY_CTRL',
        'bits': {
            0: 'ENABLE',
            1: 'RESET',
            2: 'SLEEP',
            3: 'PARTIAL_UPDATE',
            # ... more bits
        },
        'access': 'RW',
        'description': 'Display control register'
    },
    0x40000004: {
        'name': 'DISPLAY_STATUS',
        'bits': {
            0: 'BUSY',
            1: 'READY',
            2: 'ERROR',
            # ... more bits
        },
        'access': 'RO',
        'description': 'Display status register'
    },
    # ... more registers
}
```

## Analysis Tools Development

### Python Analysis Framework

#### `python/analyzer.py`
```python
#!/usr/bin/env python3
"""
Framework for analyzing captured data and firmware.
"""
from dataclasses import dataclass
from typing import Dict, List, Optional
import struct
import json
from pathlib import Path

@dataclass
class AnalysisResult:
    """Container for analysis results."""
    findings: List[Dict]
    confidence: float
    recommendations: List[str]
    raw_data: Optional[bytes] = None

class ProtocolAnalyzer:
    """Analyze BLE protocol captures."""
    
    def __init__(self, capture_file: Path):
        self.capture_file = capture_file
        self.packets = self._load_capture()
        
    def analyze_communication_patterns(self) -> AnalysisResult:
        """Analyze communication patterns in capture."""
        findings = []
        
        # Group packets by service/characteristic
        groups = self._group_packets()
        
        for service_uuid, packets in groups.items():
            pattern = self._identify_pattern(packets)
            if pattern:
                findings.append({
                    'service': service_uuid,
                    'pattern': pattern['type'],
                    'description': pattern['description'],
                    'confidence': pattern['confidence']
                })
                
        return AnalysisResult(
            findings=findings,
            confidence=0.8,  # Estimated confidence
            recommendations=['Test identified patterns', 'Document service behaviors']
        )
    
    def _identify_pattern(self, packets: List) -> Optional[Dict]:
        """Identify communication pattern in packet sequence."""
        # Implement pattern recognition logic
        pass
```

#### `python/image_analyzer.py`
```python
#!/usr/bin/env python3
"""
Analyze display images and update patterns.
"""
from PIL import Image
import numpy as np
from typing import Tuple, List

class ImageAnalyzer:
    """Analyze display images and update patterns."""
    
    def __init__(self, width: int = 248, height: int = 128):
        self.width = width
        self.height = height
        
    def analyze_update_pattern(self, before: bytes, after: bytes) -> Dict:
        """Analyze differences between two display states."""
        
        # Convert to numpy arrays
        before_arr = self._bytes_to_array(before)
        after_arr = self._bytes_to_array(after)
        
        # Calculate difference
        diff = before_arr != after_arr
        changed_pixels = np.sum(diff)
        
        # Find changed regions
        if changed_pixels > 0:
            rows = np.any(diff, axis=1)
            cols = np.any(diff, axis=0)
            
            y_min, y_max = np.where(rows)[0][[0, -1]]
            x_min, x_max = np.where(cols)[0][[0, -1]]
            
            region = {
                'x': x_min, 'y': y_min,
                'width': x_max - x_min + 1,
                'height': y_max - y_min + 1,
                'pixels_changed': changed_pixels,
                'percentage': changed_pixels / (self.width * self.height) * 100
            }
        else:
            region = None
            
        return {
            'changed_pixels': changed_pixels,
            'changed_region': region,
            'before_image': before_arr,
            'after_image': after_arr,
            'difference': diff
        }
```

## Documentation Standards

### Analysis Reports
Each analysis phase should produce:

#### 1. Executive Summary
- What was analyzed
- Key findings
- Confidence levels
- Next steps

#### 2. Detailed Findings
- Methodology
- Raw data
- Analysis process
- Supporting evidence

#### 3. Recommendations
- Next analysis steps
- Development priorities
- Risk assessments
- Resource requirements

### Data Organization
```
captures/
├── 2026-07-02_initial_scan/
│   ├── ble_scan.json
│   ├── power_measurements.csv
│   ├── photos/
│   │   ├── front.jpg
│   │   ├── back.jpg
│   │   └── labels.jpg
│   └── analysis_report.md
├── 2026-07-03_protocol_capture/
│   ├── session_1.json
│   ├── session_2.json
│   └── packet_analysis.md
└── 2026-07-04_disassembly/
    ├── step_by_step/
    │   ├── 01_external.jpg
    │   ├── 02_screws.jpg
    │   └── 03_internal.jpg
    ├── component_map.md
    └── pcb_analysis.md
```

## Risk Management

### Assessment Matrix
```
Risk Level │ Likelihood │ Impact  │ Mitigation
───────────┼────────────┼─────────┼─────────────
High       │ Likely     │ Severe  │ Avoid or test on spare device
Medium     │ Possible   │ Moderate│ Careful testing, backups
Low        │ Unlikely   │ Minor   │ Standard precautions
```

### Common Risks and Mitigations

#### 1. Device Bricking
- **Risk:** Permanent device failure
- **Mitigation:** 
  - Always backup before modification
  - Test on spare device if available
  - Have recovery plan

#### 2. Data Loss
- **Risk:** Loss of factory firmware
- **Mitigation:**
  - Multiple backup copies
  - Verify backup integrity
  - Store in version control

#### 3. Safety Hazards
- **Risk:** Electrical or chemical injury
- **Mitigation:**
  - Follow safety protocols
  - Use proper PPE
  - Work in well-ventilated area

#### 4. Legal Issues
- **Risk:** Violation of terms or laws
- **Mitigation:**
  - Only analyze owned devices
  - Respect intellectual property
  - Focus on interoperability

## Community Collaboration

### Sharing Findings
1. **Documentation**
   - Clear, reproducible methods
   - Annotated photos and data
   - Version-controlled reports

2. **Code Sharing**
   - Open source tools
   - Well-documented APIs
   - Test cases and examples

3. **Communication**
   - Regular progress updates
   - Clear issue reporting
   - Collaborative problem solving

### Contribution Guidelines
1. **Quality Standards**
   - Reproducible results
   - Proper documentation
   - Peer review for major findings

2. **Ethical Standards**
   - Respect for others' work
   - Proper attribution
   - Responsible disclosure

3. **Technical Standards**
   - Code follows project style
   - Tests for new functionality
   - Documentation updates

## Continuous Improvement

### Learning Loop
```
     Analyze
       │
       ↓
    Document
       │
       ↓
  Implement
       │
       ↓
     Test
       │
       ↓
   Refine ←────┐
       │       │
       └───────┘
```

### Process Refinement
1. **After Each Phase**
   - Review what worked well
   - Identify improvements
   - Update procedures

2. **Tool Development**
   - Automate repetitive tasks
   - Improve analysis capabilities
   - Enhance documentation

3. **Knowledge Management**
   - Maintain searchable database
   - Cross-reference findings
   - Build knowledge graph

## Resources and References

### Online Resources
- [Reverse Engineering Stack Exchange](https://reverseengineering.stackexchange.com/)
- [EEVblog Forum](https://www.eevblog.com/forum/)
- [Hackaday](https://hackaday.com/)
- [ChipDB](http://www.chipdb.org/) - Component markings database

### Books and Publications
- *The Hardware Hacker* by Andrew "bunnie" Huang
- *The Art of Electronics* by Horowitz and Hill
- *Practical Electronics for Inventors* by Scherz and Monk
- *Open Circuits* by Windell Oskay and Eric Schlaepfer

### Software Resources
- [Kicad](https://www.kicad.org/) - PCB design and analysis
- [Sigrok](https://sigrok.org/) - Signal analysis software
- [Ghidra](https://ghidra-sre.org/) - Software reverse engineering
- [Binwalk](https://github.com/ReFirmLabs/binwalk) - Firmware analysis tool

---

*This workflow is iterative and adaptive. As more is learned about the SES-imagotag E300, the approach should be refined to focus on the most productive areas of investigation.*