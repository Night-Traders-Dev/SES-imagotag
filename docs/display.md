# E-Ink Display Subsystem

## Overview

The SES-imagotag E300 uses a 248×128 pixel monochrome E-Ink (Electrophoretic) display. This document covers the display architecture, driver design, and implementation details.

## Display Specifications

### Physical Characteristics
- **Resolution:** 248×128 pixels
- **Active Area:** ~90×46mm (estimated)
- **Pixel Pitch:** ~0.363mm
- **Color Depth:** 1-bit (black/white)
- **Refresh Time:** 1-2 seconds (typical)
- **Viewing Angle:** 180°+
- **Contrast Ratio:** >10:1

### Electrical Characteristics
- **Interface:** Likely SPI or I2C
- **Operating Voltage:** 3.3V for logic, 15-20V for display drive
- **Current Consumption:**
  - Sleep: <10µA
  - Idle: <100µA  
  - Active (no refresh): ~1mA
  - Refresh: 10-50mA (peak)

## Display Controller Architecture

### Unknown Controller Details
The exact display controller model is unknown. Common candidates include:
- **Pervasive Displays** EPxx series
- **Good Display** GDEWxxx series  
- **Waveshare** E-Ink drivers
- Custom ASIC by SES-imagotag

### Interface Analysis
Based on typical E-Ink controllers:

**SPI Interface (Most Likely):**
```
CS#    - Chip select (active low)
SCLK   - Serial clock
MOSI   - Master out, slave in
DC#    - Data/Command select
RESET# - Hardware reset
BUSY   - Status indicator
```

**I2C Interface (Possible):**
```
SCL    - Serial clock
SDA    - Serial data  
RESET# - Hardware reset
BUSY   - Status indicator
```

## Driver Architecture

### Design Principles
1. **Abstraction Layer** - Isolate controller-specific code
2. **Power Optimization** - Minimize display power consumption
3. **Partial Updates** - Support efficient screen updates
4. **Framebuffer Management** - Efficient memory usage
5. **Temperature Compensation** - Adjust for environmental conditions

### Component Layers

#### Layer 1: Hardware Interface
```c
// Abstract display interface
typedef struct {
    int (*init)(void);
    int (*reset)(void);
    int (*sleep)(void);
    int (*write_command)(uint8_t cmd);
    int (*write_data)(uint8_t *data, size_t len);
    int (*read_status)(void);
    int (*wait_ready)(void);
} display_interface_t;
```

#### Layer 2: Controller Driver
```c
// Controller-specific implementation
typedef struct {
    display_interface_t interface;
    
    // Controller-specific functions
    int (*set_lut)(const uint8_t *lut);
    int (*set_window)(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
    int (*set_cursor)(uint16_t x, uint16_t y);
    int (*update_display)(void);
    int (*partial_update)(uint16_t x, uint16_t y, uint16_t w, uint16_t h);
} display_controller_t;
```

#### Layer 3: Framebuffer Manager
```c
// Framebuffer management
typedef struct {
    uint8_t *buffer;
    size_t buffer_size;
    
    // Dirty rectangle tracking
    uint16_t dirty_x1, dirty_y1;
    uint16_t dirty_x2, dirty_y2;
    bool is_dirty;
    
    // Double buffering support
    uint8_t *back_buffer;
} framebuffer_t;
```

#### Layer 4: Display Manager
```c
// High-level display management
typedef struct {
    display_controller_t *controller;
    framebuffer_t *framebuffer;
    
    // Power management
    power_state_t power_state;
    uint32_t last_update_time;
    
    // Refresh scheduling
    refresh_mode_t refresh_mode;
    uint32_t refresh_interval;
} display_manager_t;
```

## Framebuffer Design

### Memory Layout
```
Total pixels: 248 × 128 = 31,744 pixels
Bits required: 31,744 bits = 3,968 bytes
With padding: 4,096 bytes (4KB) recommended
```

### Buffer Organization
```c
// 1-bit per pixel, packed horizontally
// Byte 0: Pixels 0-7 (MSB = pixel 0, LSB = pixel 7)
// Byte 1: Pixels 8-15
// ...
// Each row: 31 bytes (248 bits)
// Total rows: 128
```

### API Functions
```c
// Framebuffer API
int fb_init(framebuffer_t *fb, size_t width, size_t height);
int fb_clear(framebuffer_t *fb, uint8_t color);
int fb_set_pixel(framebuffer_t *fb, uint16_t x, uint16_y y, uint8_t color);
int fb_draw_line(framebuffer_t *fb, uint16_t x1, uint16_t y1, 
                 uint16_t x2, uint16_t y2, uint8_t color);
int fb_draw_rect(framebuffer_t *fb, uint16_t x, uint16_t y,
                 uint16_t w, uint16_t h, uint8_t color, bool fill);
int fb_draw_text(framebuffer_t *fb, uint16_t x, uint16_t y,
                 const char *text, const font_t *font, uint8_t color);
int fb_blit(framebuffer_t *dest, uint16_t dx, uint16_t dy,
            framebuffer_t *src, uint16_t sx, uint16_t sy,
            uint16_t w, uint16_t h);
```

## Power Management

### Power States
1. **ACTIVE** - Full operation, ready for updates
2. **IDLE** - Reduced power, maintains display
3. **SLEEP** - Minimal power, display preserved
4. **DEEP SLEEP** - Lowest power, requires full reinit

### Power Optimization Techniques
- **Partial Updates** - Only refresh changed areas
- **Refresh Scheduling** - Batch updates to minimize wakeups
- **Temperature-Based Timing** - Adjust refresh rates based on temperature
- **Adaptive LUTs** - Optimize waveform tables for conditions

## Partial Refresh Implementation

### Dirty Rectangle Tracking
```c
typedef struct {
    uint16_t x1, y1;  // Top-left corner
    uint16_t x2, y2;  // Bottom-right corner
    bool valid;
} dirty_rect_t;

// Track modified areas
void mark_dirty(framebuffer_t *fb, uint16_t x, uint16_t y, 
                uint16_t width, uint16_t height);

// Get bounding box of dirty areas
dirty_rect_t get_dirty_rect(framebuffer_t *fb);

// Clear dirty tracking
void clear_dirty(framebuffer_t *fb);
```

### Partial Update Algorithm
1. **Detection** - Track modified pixels
2. **Batching** - Group nearby dirty areas
3. **Optimization** - Skip updates if changes are minimal
4. **Execution** - Send only changed region to display

## Waveform and LUT Management

### Look-Up Tables (LUTs)
E-Ink displays require waveform LUTs for proper pixel transitions. These tables define the voltage sequences for:
- Black → White transitions
- White → Black transitions
- Partial refresh sequences
- Temperature compensation

### LUT Storage
```c
// Default LUT for 25°C
static const uint8_t default_lut[] = {
    // Waveform data (exact format depends on controller)
    0x80, 0x60, 0x40, 0x00, 0x00, 0x00, 0x00,
    // ... more waveform data
};

// Temperature-compensated LUTs
static const lut_table_t temperature_luts[] = {
    { .temp_c = -10, .lut = lut_m10c, .lut_size = sizeof(lut_m10c) },
    { .temp_c = 0,   .lut = lut_0c,   .lut_size = sizeof(lut_0c) },
    { .temp_c = 10,  .lut = lut_10c,  .lut_size = sizeof(lut_10c) },
    { .temp_c = 25,  .lut = lut_25c,  .lut_size = sizeof(lut_25c) },
    { .temp_c = 40,  .lut = lut_40c,  .lut_size = sizeof(lut_40c) },
};
```

## Temperature Compensation

### Importance
E-Ink refresh characteristics vary with temperature:
- **Cold temperatures** - Slower refresh, may require different waveforms
- **Hot temperatures** - Faster refresh, risk of ghosting
- **Optimal range** - 15-25°C for best performance

### Implementation
```c
typedef struct {
    int8_t temperature_c;      // Current temperature
    const uint8_t *active_lut; // Current LUT in use
    uint32_t refresh_time_ms;  // Current refresh timing
} temperature_context_t;

// Temperature monitoring and adjustment
int update_temperature_compensation(temperature_context_t *ctx, int8_t new_temp);
```

## Initialization Sequence

### Typical Startup Flow
1. **Hardware Reset** - Assert and release RESET pin
2. **Interface Setup** - Configure SPI/I2C parameters
3. **Power On** - Enable display power supply
4. **Controller Init** - Send initialization commands
5. **LUT Loading** - Load waveform tables
6. **Clear Display** - Set all pixels to known state
7. **Enter Ready State** - Prepare for updates

### Example Sequence
```c
// Estimated initialization commands
static const uint8_t init_sequence[] = {
    0x12, 0x00,       // Software reset
    0x74, 0x54,       // Set analog block control
    0x7E, 0x3B,       // Set digital block control
    0x01, 0x27, 0x01, 0x00,  // Driver output control
    0x11, 0x03,       // Data entry mode
    0x44, 0x00, 0x0F, // Set RAM X address
    0x45, 0x00, 0x00, 0x27, 0x01, // Set RAM Y address
    0x3C, 0x03,       // Border waveform
    0x18, 0x80,       // Temperature sensor
    0x21, 0x00,       // Display update control
    0x20,             // Master activation
};
```

## Update Sequences

### Full Refresh
1. Set update region to entire display
2. Send framebuffer data
3. Issue refresh command
4. Wait for BUSY signal
5. Enter low-power mode

### Partial Refresh
1. Calculate dirty region bounds
2. Set update window to dirty region
3. Send only changed data
4. Issue partial refresh command
5. Wait for completion

### Fast Refresh (if supported)
1. Use simplified waveform
2. May have reduced quality
3. Suitable for text updates

## Error Handling

### Common Failure Modes
1. **Busy Timeout** - Display not responding
2. **Communication Error** - SPI/I2C failure
3. **Power Fault** - Display voltage issues
4. **Temperature Out of Range** - Outside operating limits

### Recovery Strategies
```c
typedef enum {
    DISPLAY_OK = 0,
    DISPLAY_BUSY_TIMEOUT,
    DISPLAY_COMM_ERROR,
    DISPLAY_POWER_FAULT,
    DISPLAY_TEMP_RANGE,
    DISPLAY_UNKNOWN_ERROR
} display_error_t;

// Error recovery
display_error_t handle_display_error(display_error_t error) {
    switch (error) {
        case DISPLAY_BUSY_TIMEOUT:
            hardware_reset();
            return reinitialize_display();
        case DISPLAY_COMM_ERROR:
            reset_interface();
            return test_communication();
        // ... other cases
    }
}
```

## Performance Optimization

### Memory Optimization
- **Framebuffer Compression** - Run-length encoding for sparse updates
- **Delta Compression** - Store only changed pixels
- **Glyph Caching** - Cache rendered text characters

### Power Optimization
- **Update Batching** - Group multiple changes
- **Refresh Skipping** - Skip unnecessary updates
- **Sleep Timing** - Enter sleep between updates

### Speed Optimization
- **DMA Transfers** - Use DMA for data transfer
- **Command Batching** - Group related commands
- **Pipeline Optimization** - Overlap computation and transfer

## Testing and Validation

### Unit Tests
```python
# Python test framework for display driver
def test_framebuffer_operations():
    fb = Framebuffer(248, 128)
    fb.clear(0)
    fb.set_pixel(10, 10, 1)
    assert fb.get_pixel(10, 10) == 1
    
def test_dirty_rectangle_tracking():
    fb = Framebuffer(248, 128)
    fb.draw_rect(50, 50, 100, 50, 1, fill=True)
    dirty = fb.get_dirty_rect()
    assert dirty.valid == True
    assert dirty.x1 == 50 and dirty.y1 == 50
```

### Hardware Tests
1. **Pattern Display** - Test all pixels
2. **Refresh Timing** - Measure update times
3. **Power Consumption** - Verify power specs
4. **Temperature Testing** - Test across temperature range

## Reverse Engineering Approach

### Phase 1: Protocol Analysis
1. **Signal Probing** - Identify display interface pins
2. **Protocol Capture** - Record factory firmware communication
3. **Command Decoding** - Reverse engineer command set
4. **Timing Analysis** - Measure signal timing requirements

### Phase 2: Controller Identification
1. **Component Markings** - Identify controller IC
2. **Datasheet Search** - Find controller documentation
3. **Register Mapping** - Map command and data registers
4. **Feature Discovery** - Identify supported features

### Phase 3: Driver Development
1. **Interface Implementation** - Create hardware interface layer
2. **Command Implementation** - Implement discovered commands
3. **Testing** - Verify against factory behavior
4. **Optimization** - Improve performance and power

## Tools for Analysis

### Hardware Tools
- **Logic Analyzer** - For SPI/I2C protocol capture
- **Oscilloscope** - For timing analysis
- **Multimeter** - For voltage and continuity testing
- **Thermal Camera** - For temperature distribution

### Software Tools
- **Protocol Analyzers** - Saleae Logic, PulseView
- **Python Scripts** - Custom analysis tools in this repository
- **Image Processing** - For comparing display output

## Known Unknowns

### Critical Unknowns
1. **Controller Model** - Required for correct initialization
2. **Interface Protocol** - SPI vs I2C vs parallel
3. **Command Set** - Exact command bytes and meanings
4. **LUT Requirements** - Waveform data format

### Secondary Unknowns
1. **Timing Parameters** - Exact signal timing
2. **Power Sequencing** - Voltage ramp requirements
3. **Temperature Sensor** - Interface and calibration
4. **Partial Refresh Support** - Capabilities and limitations

## Next Steps

### Immediate Actions
1. **Physical Inspection** - Identify display connector and controller
2. **Signal Probing** - Determine interface type
3. **Protocol Capture** - Record factory update sequences
4. **Document Findings** - Update this document with discoveries

### Development Priorities
1. **Create Interface Abstraction** - Support multiple interface types
2. **Implement Mock Driver** - For software testing
3. **Develop Analysis Tools** - For protocol decoding
4. **Create Test Patterns** - For hardware validation

## Safety Notes

### Electrical Safety
- **High Voltage Warning** - E-Ink panels require 15-20V drive voltage
- **Static Sensitivity** - E-Ink components are ESD sensitive
- **Power Sequencing** - Incorrect sequencing can damage display

### Handling Precautions
- **Fragile Components** - Display glass is brittle
- **Connector Care** - ZIF connectors are delicate
- **Temperature Limits** - Avoid extreme temperatures during testing

## References

### E-Ink Technology
- [E-Ink Technology Overview](https://www.eink.com/technology.html)
- [Pervasive Displays Documentation](https://www.pervasivedisplays.com/)
- [Good Display Specifications](https://www.good-display.com/)

### Related Projects
- [Open Book Display](https://github.com/joeycastillo/The-Open-Book)
- [Inky Display Drivers](https://github.com/pimoroni/inky)
- [Waveshare E-Paper Drivers](https://www.waveshare.com/wiki/E-Paper)

### Standards
- SPI Specification
- I2C Specification
- E-Ink Display Timing Standards

---

*This document will be updated as display hardware is analyzed and driver development progresses.*