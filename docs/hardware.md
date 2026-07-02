# Hardware Specifications

## Device Overview

**Manufacturer:** SES-imagotag
**Model:** E300 Electronic Shelf Label
**Hardware Model:** EDB2-0210-A
**SoC:** Qualcomm QCC710 Bluetooth Low Energy SoC

## Physical Characteristics

### Dimensions
- **Width:** Approximately 120mm (estimated)
- **Height:** Approximately 60mm (estimated) 
- **Thickness:** Approximately 8mm (estimated)
- **Weight:** ~30g (estimated with battery)

### Display
- **Type:** Monochrome E-Ink (Electrophoretic Display)
- **Resolution:** 248×128 pixels
- **Active Area:** Approximately 90×46mm
- **Pixel Pitch:** ~0.363mm (estimated)
- **Color:** Black and white
- **Grayscale:** 1-bit (black/white)
- **Refresh Time:** 1-2 seconds (typical for E-Ink)
- **Viewing Angle:** 180° (typical for E-Ink)
- **Contrast Ratio:** >10:1

### Battery
- **Type:** CR2477 coin cell
- **Voltage:** 3V nominal
- **Capacity:** ~1000mAh (typical)
- **Operating Temperature:** -20°C to +60°C
- **Expected Life:** 1+ years (depending on usage)

## System-on-Chip (SoC)

### Qualcomm QCC710
**Architecture:** ARM Cortex-M series (exact variant TBD)
**BLE Version:** Bluetooth 5.2 or later
**Features:**
- Bluetooth Low Energy radio
- Integrated power management
- Multiple GPIOs
- SPI, I2C interfaces
- Timers and RTC
- Flash memory controller
- Security features (AES, SHA)

**Unknown Specifications:**
- Exact CPU core (Cortex-M0, M0+, M4?)
- Clock speed
- Flash memory size
- RAM size
- Peripheral set

## Display Subsystem

### Display Controller (Unknown)
**Interface:** Likely SPI or I2C
**Features:**
- E-Ink panel control
- Power management
- Partial refresh support
- Temperature compensation

**To Be Discovered:**
- Controller model (Pervasive Displays, Good Display, etc.)
- Command set
- Timing requirements
- Power sequencing

### Display Connector
**Type:** ZIF (Zero Insertion Force) or elastomeric connector
**Pin Count:** ~20-40 pins (estimated)
**Signals Likely Present:**
- VDD (3.3V)
- GND
- SCLK (SPI clock)
- MOSI (SPI data out)
- CS (Chip select)
- DC (Data/Command)
- RESET
- BUSY
- Temperature sensor

## Power Management

### Power Distribution
- **Main Supply:** CR2477 battery (3V)
- **Display Voltage:** Likely boosted to 15-20V for E-Ink
- **SoC Voltage:** 1.8-3.3V (internal regulation)

### Power Components
- **DC-DC Converters:** For display voltage generation
- **LDO Regulators:** For SoC and peripheral power
- **Power Switches:** For display power control
- **Battery Monitor:** Voltage measurement circuit

## Communication Interfaces

### BLE Antenna
- **Type:** PCB trace antenna or chip antenna
- **Frequency:** 2.4GHz ISM band
- **Range:** ~10m (typical for shelf label)
- **Output Power:** 0-10dBm (configurable)

### Debug Interface
**Likely Present:**
- **SWD:** Serial Wire Debug (2-wire)
- **UART:** Serial console output
- **Test Points:** For factory programming

**To Be Discovered:**
- Debug connector type (Tag-Connect, pogo pins)
- Pinout
- Voltage levels

## Sensors (If Present)

### Possible Sensors
- **Temperature:** For display compensation
- **Accelerometer:** For motion detection/wakeup
- **Light Sensor:** For display contrast adjustment
- **Button/LED:** For user interaction

## Mechanical Design

### Enclosure
- **Material:** Plastic (ABS or similar)
- **Mounting:** Adhesive backing or clip
- **Sealing:** Likely IP54 or similar for retail environments
- **Display Window:** Clear protective layer

### Internal Construction
- **Main PCB:** Single board with SoC and display connector
- **Display Module:** Separate E-Ink panel with controller
- **Battery Holder:** Spring contacts for coin cell
- **Antenna:** Integrated on PCB

## Pinout Analysis

### Display Connector (Estimated)
```
Pin 1:  VDD (3.3V)
Pin 2:  GND
Pin 3:  SCLK (SPI clock)
Pin 4:  MOSI (SPI data out)
Pin 5:  CS (Chip select)
Pin 6:  DC (Data/Command)
Pin 7:  RESET
Pin 8:  BUSY
Pin 9:  Temperature sensor
Pin 10: Display voltage control
...
```

### Debug Connector (Estimated)
```
Pin 1:  VDD (3.3V)
Pin 2:  SWDIO
Pin 3:  SWCLK
Pin 4:  GND
Pin 5:  UART TX
Pin 6:  UART RX
Pin 7:  RESET
Pin 8:  BOOT0 (boot mode select)
```

**Note:** Actual pinout requires physical inspection and testing.

## Electrical Characteristics

### Power Consumption
**Sleep Mode:** <10µA (target)
**Idle Mode:** <100µA (target)
**Active Mode (display off):** ~1-5mA
**Display Update:** ~10-50mA (peak during refresh)
**BLE Transmission:** ~5-20mA (depending on power level)

### Voltage Levels
- **Battery Input:** 2.0-3.2V (CR2477 operating range)
- **SoC Core:** 1.8V (internal)
- **I/O Voltage:** 3.3V
- **Display Drive:** 15-20V (for E-Ink)

### Current Limits
- **Battery Max Current:** ~50mA continuous
- **Display Peak Current:** Limited by DC-DC converter
- **SoC Peak Current:** ~20mA

## Thermal Characteristics

### Operating Temperatures
- **Display Operating:** 0°C to 50°C (typical for E-Ink)
- **Storage Temperature:** -20°C to 60°C
- **Refresh Time Variation:** Slower at low temperatures

### Heat Dissipation
- **Primary Heat Source:** DC-DC converter during display updates
- **Secondary Heat Source:** BLE radio during transmission
- **Thermal Management:** Passive dissipation through PCB

## Environmental Specifications

### Humidity
- **Operating:** 20% to 80% RH (non-condensing)
- **Storage:** 10% to 90% RH

### Mechanical
- **Shock Resistance:** 1000g (typical for retail)
- **Vibration:** 10-500Hz, 2g

### ESD Protection
- **Human Body Model:** ±8kV (typical)
- **Charged Device Model:** ±500V (typical)

## Manufacturing Considerations

### Assembly
- **Surface Mount:** Majority of components
- **Through-Hole:** Battery holder, connectors
- **Display Attachment:** Pressure-sensitive adhesive

### Testing
- **Factory Programming:** Via debug interface
- **Display Test:** Pattern display verification
- **BLE Test:** Radio functionality verification
- **Battery Test:** Current consumption measurement

## Reverse Engineering Approach

### Phase 1: Non-Invasive Analysis
1. **BLE Scanning** - Identify services and characteristics
2. **Protocol Capture** - Record factory firmware communication
3. **Power Analysis** - Measure current consumption patterns
4. **Thermal Imaging** - Identify active components

### Phase 2: External Inspection
1. **Visual Inspection** - Component identification
2. **X-ray Imaging** - PCB layer and trace analysis
3. **Multimeter Testing** - Continuity and voltage measurements
4. **Oscilloscope Analysis** - Signal timing and waveforms

### Phase 3: Controlled Disassembly
1. **Enclosure Opening** - Careful separation without damage
2. **PCB Removal** - Documenting connections and orientation
3. **Component Identification** - Datasheet lookup for key ICs
4. **Pin Probing** - Signal measurement during operation

### Phase 4: Invasive Analysis (If Required)
1. **PCB Trace Following** - Using continuity tester
2. **Component Desoldering** - For detailed examination
3. **Firmware Extraction** - Reading flash contents via debug interface
4. **Register Dumping** - Reading peripheral registers during operation

## Safety Considerations

### Electrical Safety
- **High Voltage Warning:** E-Ink displays require 15-20V drive voltage
- **Battery Safety:** Coin cells can deliver high short-circuit current
- **ESD Protection:** Wear grounding strap when handling

### Component Protection
- **Display Sensitivity:** E-Ink panels are fragile and sensitive to static
- **Connector Care:** ZIF connectors are delicate and easy to damage
- **Thermal Limits:** Excessive heat can damage display and components

### Personal Safety
- **Eye Protection:** When using magnification tools
- **Ventilation:** When soldering or using chemicals
- **Tool Safety:** Proper use of cutting and prying tools

## Tools Required for Analysis

### Basic Tools
- Multimeter (digital, auto-ranging)
- Soldering iron (temperature controlled)
- Screwdrivers (various sizes, including Torx)
- Tweezers and spudgers

### Advanced Tools
- Oscilloscope (100MHz+, 2+ channels)
- Logic analyzer (for SPI/I2C decoding)
- Thermal camera (for heat analysis)
- JTAG/SWD debugger (Segger J-Link, ST-Link)
- BLE sniffer (nRF Sniffer, Ubertooth)

### Software Tools
- **Protocol Analyzers:** Wireshark with BLE plugins
- **Reverse Engineering:** Ghidra, IDA Pro (for firmware analysis)
- **PCB Analysis:** KiCad for schematic recreation
- **Data Analysis:** Python with scientific libraries

## Known Unknowns & Research Questions

### Critical Unknowns
1. **Display Controller Model** - Required for driver development
2. **QCC710 Memory Map** - Essential for firmware development
3. **Debug Interface Pinout** - Required for programming and debugging
4. **Power Management IC** - Affects power optimization

### Secondary Unknowns
1. **Peripheral Configuration** - GPIO assignments, alternate functions
2. **Factory BLE Services** - UUIDs and data formats
3. **Display Update Protocol** - Command structure and timing
4. **Battery Monitoring Circuit** - Measurement method and accuracy

## Next Steps for Hardware Analysis

### Immediate Actions
1. **BLE Service Discovery** - Use `tools/ble_scanner.py`
2. **Protocol Recording** - Use `tools/protocol_logger.py`
3. **Power Consumption Baseline** - Measure with multimeter
4. **Thermal Baseline** - Record temperatures during operation

### Medium-Term Actions
1. **Controlled Disassembly** - Document internal construction
2. **Component Identification** - Look up markings on key ICs
3. **PCB Photography** - High-resolution images for trace following
4. **Signal Probing** - Identify display interface signals

### Long-Term Actions
1. **Schematic Recreation** - Reverse engineer PCB layout
2. **Firmware Extraction** - Read factory firmware via debug port
3. **Register Documentation** - Map peripheral registers
4. **Driver Implementation** - Based on discovered interfaces

## Documentation Updates

This document should be updated as hardware information is discovered. Each section should include:
- **Confirmed Information** - Verified through testing
- **Estimated Information** - Based on similar hardware
- **Unknown Information** - Marked for future discovery
- **Discovery Method** - How the information was obtained

## Contributing Hardware Information

When contributing hardware discoveries:
1. **Document Method** - How you discovered the information
2. **Include Evidence** - Photos, measurements, logs
3. **Note Confidence** - How certain you are of the information
4. **Update Relevant Sections** - Keep all documentation synchronized