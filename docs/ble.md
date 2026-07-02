# Bluetooth Low Energy (BLE) Subsystem

## Overview

The SES-imagotag E300 uses the Qualcomm QCC710 BLE SoC for wireless communication. This document covers the BLE architecture, services, and implementation details for both reverse engineering and open firmware development.

## BLE Specifications

### QCC710 Capabilities
**Bluetooth Version:** 5.2 or later (exact version TBD)
**Features:**
- Bluetooth Low Energy (BLE)
- Enhanced Data Rate (EDR) support
- Long Range (LE Coded PHY)
- High Speed (2M PHY)
- Advertising Extensions
- Multiple Advertisement Sets
- LE Audio support (likely disabled)

**Radio Characteristics:**
- **Frequency:** 2.4GHz ISM band (2402-2480MHz)
- **Channels:** 40 advertising/data channels, 3 advertising channels
- **Output Power:** Configurable (likely 0-10dBm)
- **Sensitivity:** -95dBm or better (typical)

### Device Role
The E300 primarily operates as:
- **Peripheral** - Accepts connections from central devices
- **Broadcaster** - Advertises availability and status
- **Observer** - May scan for other devices (if needed)

## BLE Architecture

### Design Principles
1. **Abstraction Layer** - Isolate vendor-specific BLE stack
2. **Service-Oriented** - Modular GATT service design
3. **Security First** - Proper authentication and encryption
4. **Power Optimized** - Minimize radio power consumption
5. **Discoverable** - Clear service and characteristic organization

### Component Layers

#### Layer 1: Hardware Abstraction
```c
// Abstract BLE radio interface
typedef struct {
    int (*init)(void);
    int (*deinit)(void);
    int (*start_advertising)(const ble_advert_t *advert);
    int (*stop_advertising)(void);
    int (*set_tx_power)(int8_t power_dbm);
    int (*get_rssi)(int16_t *rssi);
} ble_radio_t;
```

#### Layer 2: BLE Stack Interface
```c
// BLE stack abstraction (vendor-specific implementation)
typedef struct {
    int (*stack_init)(void);
    int (*stack_start)(void);
    int (*create_service)(const ble_service_t *service);
    int (*update_characteristic)(uint16_t handle, const uint8_t *data, size_t len);
    int (*notify_characteristic)(uint16_t handle, const uint8_t *data, size_t len);
    int (*set_security)(const ble_security_t *security);
} ble_stack_t;
```

#### Layer 3: GATT Service Framework
```c
// GATT service management
typedef struct {
    uuid_t uuid;
    bool primary;
    
    ble_characteristic_t *characteristics;
    size_t num_characteristics;
    
    // Service callbacks
    service_read_cb_t on_read;
    service_write_cb_t on_write;
    service_notify_cb_t on_notify;
} ble_service_t;
```

#### Layer 4: Application Interface
```c
// Application-facing BLE API
typedef struct {
    int (*connect)(void);
    int (*disconnect)(void);
    int (*send_data)(const uint8_t *data, size_t len);
    int (*receive_data)(uint8_t *buffer, size_t max_len, size_t *received);
    int (*set_mtu)(uint16_t mtu);
    int (*get_connection_info)(ble_connection_t *info);
} ble_app_api_t;
```

## GATT Services Design

### Required Services
Based on typical electronic shelf label functionality:

#### 1. Device Information Service (DIS)
**UUID:** 0x180A (Standard)
**Characteristics:**
- Manufacturer Name String (0x2A29)
- Model Number String (0x2A24)
- Serial Number String (0x2A25)
- Hardware Revision String (0x2A27)
- Firmware Revision String (0x2A26)
- Software Revision String (0x2A28)

#### 2. Battery Service (BAS)
**UUID:** 0x180F (Standard)
**Characteristics:**
- Battery Level (0x2A19) - Read, Notify
- Battery Power State (0x2A1A) - Read (optional)

#### 3. Custom Image Transfer Service
**UUID:** Custom (TBD through reverse engineering)
**Purpose:** Image upload for display updates
**Characteristics:**
- Image Data (Write, Write Without Response)
- Image Control (Write, Read)
- Transfer Status (Read, Notify)
- Display Status (Read, Notify)

#### 4. Debug Console Service
**UUID:** Custom (TBD)
**Purpose:** Diagnostic and debugging interface
**Characteristics:**
- Console Output (Read, Notify)
- Console Input (Write)
- System Status (Read)
- Log Data (Read, Notify)

#### 5. Configuration Service
**UUID:** Custom (TBD)
**Purpose:** Device configuration and settings
**Characteristics:**
- Settings Data (Read, Write)
- Factory Reset (Write)
- Device Name (Read, Write)
- Sleep Configuration (Read, Write)

### Service Implementation Example
```c
// Image transfer service implementation
static const ble_characteristic_t image_service_chars[] = {
    {
        .uuid = {0x00, 0x00, 0x00, 0x01}, // Image Data UUID
        .properties = CHAR_PROP_WRITE | CHAR_PROP_WRITE_WO_RESP,
        .permissions = PERM_WRITE,
        .value = NULL,
        .value_len = 0,
        .max_len = 512, // MTU - overhead
        .on_write = image_data_write_handler,
    },
    {
        .uuid = {0x00, 0x00, 0x00, 0x02}, // Image Control UUID
        .properties = CHAR_PROP_READ | CHAR_PROP_WRITE,
        .permissions = PERM_READ | PERM_WRITE,
        .value = &image_control,
        .value_len = sizeof(image_control),
        .max_len = sizeof(image_control),
        .on_read = image_control_read_handler,
        .on_write = image_control_write_handler,
    },
};

static const ble_service_t image_service = {
    .uuid = {0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF0, 0x12, 0x34, 0x56, 0x78, 0x9A, 0xBC, 0xDE, 0xF1},
    .primary = true,
    .characteristics = image_service_chars,
    .num_characteristics = sizeof(image_service_chars) / sizeof(image_service_chars[0]),
    .on_read = NULL,
    .on_write = NULL,
    .on_notify = NULL,
};
```

## Advertising Strategy

### Advertisement Types
1. **Connectable Advertisement** - For initial pairing and connection
2. **Non-connectable Advertisement** - For status broadcasting
3. **Extended Advertisement** - For larger payloads (if supported)
4. **Periodic Advertisement** - For synchronized updates (if needed)

### Advertisement Payload
```c
typedef struct {
    // Flags
    uint8_t flags;
    
    // Complete Local Name or Shortened Local Name
    char device_name[32];
    
    // Manufacturer Specific Data
    uint8_t manufacturer_id[2];
    uint8_t custom_data[26]; // Max 26 bytes in standard advert
    
    // Service UUIDs
    uuid_t service_uuids[4];
    
    // Tx Power Level
    int8_t tx_power;
    
    // Appearance
    uint16_t appearance;
} ble_advert_data_t;
```

### Advertising Intervals
- **Fast Advertising:** 20-60ms (during pairing)
- **Slow Advertising:** 100-1000ms (normal operation)
- **Background Advertising:** 1000-5000ms (battery saving)

## Security Architecture

### Pairing Methods
1. **Just Works** - For simple, low-security applications
2. **Passkey Entry** - For medium security (if display supports)
3. **Out of Band** - For high security (not typical for shelf labels)

### Bonding and Encryption
- **Bonding** - Store pairing information for reconnection
- **Encryption** - AES-CCM for data confidentiality
- **Authentication** - MITM protection if needed

### Security Levels
```c
typedef enum {
    SEC_LEVEL_NONE = 0,      // No security
    SEC_LEVEL_ENC_NO_MITM,   // Encryption, no MITM protection
    SEC_LEVEL_ENC_WITH_MITM, // Encryption with MITM protection
    SEC_LEVEL_SIGNED_NO_MITM,// Signed data, no MITM
    SEC_LEVEL_SIGNED_WITH_MITM // Signed data with MITM
} ble_security_level_t;
```

## Power Management

### BLE Power States
1. **Radio Off** - Minimum power, no BLE functionality
2. **Advertising Only** - Periodic advertisements, no connections
3. **Connected - Low Power** - Maintain connection with minimal traffic
4. **Connected - Active** - Full bandwidth, higher power

### Power Optimization Techniques
- **Connection Interval** - Longer intervals for lower power
- **Slave Latency** - Skip connection events when no data
- **Advertising Interval** - Longer intervals when not expecting connections
- **Tx Power Reduction** - Lower power for shorter range
- **Selective Advertising** - Only advertise when needed

### Connection Parameters
```c
typedef struct {
    uint16_t min_interval;    // Minimum connection interval (1.25ms units)
    uint16_t max_interval;    // Maximum connection interval (1.25ms units)
    uint16_t slave_latency;   // Number of connection events to skip
    uint16_t supervision_timeout; // Supervision timeout (10ms units)
} ble_connection_params_t;

// Example: 100ms interval with low power
static const ble_connection_params_t low_power_params = {
    .min_interval = 80,    // 100ms
    .max_interval = 80,    // 100ms
    .slave_latency = 4,    // Skip up to 4 events
    .supervision_timeout = 400, // 4 seconds
};
```

## MTU and Data Transfer

### MTU Negotiation
- **Default MTU:** 23 bytes (BLE 4.0/4.1)
- **Negotiated MTU:** Up to 517 bytes (BLE 4.2+)
- **Optimization:** Larger MTU for efficient image transfer

### Data Chunking
For large data transfers (images):
```c
typedef struct {
    uint32_t total_size;
    uint32_t chunk_size;
    uint32_t current_offset;
    uint8_t *buffer;
    transfer_state_t state;
} data_transfer_t;

// Chunked transfer protocol
int send_chunked_data(data_transfer_t *transfer, uint16_t char_handle) {
    size_t remaining = transfer->total_size - transfer->current_offset;
    size_t chunk_len = MIN(remaining, transfer->chunk_size);
    
    if (chunk_len > 0) {
        ble_stack_update_char(char_handle, 
                             transfer->buffer + transfer->current_offset,
                             chunk_len);
        transfer->current_offset += chunk_len;
    }
    
    return (transfer->current_offset >= transfer->total_size) ? 0 : 1;
}
```

## Reverse Engineering Toolkit

### BLE Scanner (`tools/ble_scanner.py`)
**Features:**
- Discover nearby BLE devices
- Filter by name, RSSI, or service UUID
- Display advertisement data
- Save scan results to file
- Rich terminal interface with colors and tables

### BLE Explorer (`tools/ble_console.py`)
**Features:**
- Connect to specific device
- List all services and characteristics
- Read characteristic values
- Write to characteristics (with confirmation)
- Subscribe to notifications
- Record communication sessions

### Protocol Logger (`tools/protocol_logger.py`)
**Features:**
- Capture complete BLE sessions
- Record timestamps and data direction
- Export to JSON for analysis
- Replay captured sessions
- Annotate with comments and tags

### Packet Analyzer (`tools/packet_decoder.py`)
**Features:**
- Parse BLE packet structures
- Decode manufacturer-specific data
- Calculate checksums and validate data
- Visualize data flow and patterns
- Export to various formats (CSV, JSON, PCAP)

## Factory Protocol Analysis

### Expected Factory Services
Based on typical SES-imagotag functionality:

#### 1. Image Update Service
**Likely Characteristics:**
- Image data block transfer
- Checksum verification
- Progress reporting
- Error handling

#### 2. Configuration Service
**Likely Characteristics:**
- Price and product information
- Display settings
- Schedule information
- Store/aisle location

#### 3. Diagnostic Service
**Likely Characteristics:**
- Battery status reporting
- Display test patterns
- Memory diagnostics
- Factory test modes

### Protocol Capture Strategy
1. **Passive Monitoring** - Observe factory app communication
2. **Active Probing** - Test characteristic responses
3. **Fuzzing** - Send unexpected data to discover behavior
4. **Timing Analysis** - Measure response times and patterns

## Implementation Strategy

### Phase 1: Analysis and Discovery
1. Use Python tools to scan and explore factory firmware
2. Document all discovered services and characteristics
3. Capture and analyze communication patterns
4. Create protocol documentation

### Phase 2: Abstraction Layer Development
1. Create hardware-independent BLE interface
2. Implement mock BLE stack for testing
3. Develop service framework
4. Create security abstraction

### Phase 3: QCC710 Integration
1. Research QCC710 BLE SDK (if available)
2. Create vendor-specific implementation
3. Integrate with abstraction layer
4. Test on actual hardware

### Phase 4: Service Implementation
1. Implement standard services (DIS, BAS)
2. Create custom services for E300 functionality
3. Add security and bonding support
4. Optimize for power and performance

## Testing and Validation

### Unit Tests
```python
# Python tests for BLE framework
def test_service_creation():
    service = BLEService(uuid="12345678-1234-1234-1234-123456789abc")
    service.add_characteristic(uuid="00000001-0000-1000-8000-00805f9b34fb",
                              properties=["read", "write"])
    assert len(service.characteristics) == 1

def test_data_transfer():
    transfer = DataTransfer(total_size=4096, chunk_size=512)
    assert transfer.chunk_count == 8
    assert transfer.is_complete == False
```

### Integration Tests
1. **Hardware Testing** - Test on actual E300 hardware
2. **Interoperability Testing** - Test with various BLE central devices
3. **Range Testing** - Verify communication distance
4. **Power Testing** - Measure current consumption

### Protocol Compliance
1. **Bluetooth SIG Compliance** - Follow BLE specifications
2. **Service UUID Allocation** - Proper UUID usage
3. **Security Testing** - Validate encryption and authentication
4. **Performance Testing** - Verify data rates and latency

## Tools for Analysis

### Hardware Tools
- **BLE Sniffer** - nRF Sniffer, Ubertooth, Ellisys
- **Spectrum Analyzer** - For RF performance analysis
- **Power Analyzer** - For current consumption measurement
- **Logic Analyzer** - For debug interface analysis

### Software Tools
- **Wireshark with BTE** - BLE packet analysis
- **nRF Connect** - BLE debugging and testing
- **Custom Python Tools** - In this repository
- **QCC710 SDK Tools** - If available from Qualcomm

## Known Unknowns

### Critical Unknowns
1. **QCC710 BLE Stack API** - Vendor-specific interfaces
2. **Factory Service UUIDs** - Custom service identifiers
3. **Security Implementation** - Pairing and bonding details
4. **Power Management API** - Radio power control

### Secondary Unknowns
1. **Maximum MTU** - Supported by QCC710
2. **Connection Limits** - Maximum concurrent connections
3. **Advertising Extensions** - Support and capabilities
4. **LE Audio** - If enabled and accessible

## Safety and Security Considerations

### Security Best Practices
1. **Input Validation** - Validate all incoming data
2. **Buffer Management** - Prevent buffer overflows
3. **Authentication** - Require proper pairing
4. **Encryption** - Use BLE encryption for sensitive data

### Safety Considerations
1. **Radio Compliance** - Follow RF exposure guidelines
2. **Interference** - Avoid interfering with other devices
3. **Battery Impact** - Monitor BLE power consumption
4. **Data Integrity** - Verify critical data transfers

## Performance Targets

### Connection Performance
- **Connection Time:** < 100ms
- **Data Throughput:** > 10kbps for image transfer
- **Latency:** < 50ms for control commands
- **Reliability:** > 99% packet delivery

### Power Targets
- **Advertising Power:** < 50µA average
- **Connected Power:** < 100µA average (idle)
- **Transfer Power:** < 5mA during data transfer
- **Sleep Power:** < 10µA (BLE radio off)

## Next Steps

### Immediate Actions
1. **Scan Factory Device** - Use `tools/ble_scanner.py`
2. **Document Services** - Record all discovered UUIDs
3. **Capture Communication** - Use `tools/protocol_logger.py`
4. **Analyze Protocols** - Use `tools/packet_decoder.py`

### Development Priorities
1. **Create BLE Abstraction** - Hardware-independent interface
2. **Implement Analysis Tools** - Complete Python toolkit
3. **Research QCC710** - Find available documentation
4. **Plan Service Architecture** - Design clean service framework

## References

### Bluetooth Specifications
- [Bluetooth Core Specification](https://www.bluetooth.com/specifications/specs/core-specification/)
- [GATT Specification](https://www.bluetooth.com/specifications/specs/gatt-specification/)
- [Assigned Numbers](https://www.bluetooth.com/specifications/assigned-numbers/)

### Qualcomm QCC710
- [Qualcomm Developer Network](https://developer.qualcomm.com/)
- [QCC710 Documentation](https://www.qualcomm.com/products/technology/bluetooth/qcc710) (if available)

### Related Projects
- [Zephyr BLE Stack](https://docs.zephyrproject.org/latest/connectivity/bluetooth/)
- [BlueZ](http://www.bluez.org/) - Linux Bluetooth stack
- [BLE Security Best Practices](https://www.bluetooth.com/bluetooth-resources/bluetooth-security-best-practices/)

---

*This document will be updated as BLE hardware is analyzed and protocol details are discovered.*