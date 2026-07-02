# SES-imagotag E300 Open Firmware & Reverse Engineering Platform

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Python 3.12+](https://img.shields.io/badge/python-3.12+-blue.svg)](https://www.python.org/downloads/)
[![Platform: EDB2-0210-A](https://img.shields.io/badge/Platform-EDB2--0210--A-green.svg)]()

## 📋 Overview

This repository provides a complete open-source firmware development platform for the **SES-imagotag E300 Electronic Shelf Label** (Model: EDB2-0210-A). The goal is to transform proprietary hardware into a fully open development platform with:

- **Production-quality open firmware** for the Qualcomm QCC710 BLE SoC
- **Complete SDK** with hardware abstraction layer and drivers
- **Professional reverse engineering toolkit** for analyzing factory firmware
- **Modern development tools** for flashing, debugging, and testing

## ✨ Features

### 🛠️ Firmware & SDK
- **HAL (Hardware Abstraction Layer)** - Clean, portable abstraction of hardware peripherals
- **E-Ink Display Driver** - Full support for 248×128 monochrome E-Ink displays
- **BLE Stack Integration** - Bluetooth Low Energy GATT services and profiles
- **Modular Architecture** - Boot → HAL → Drivers → Middleware → Applications
- **Power Management** - Optimized for battery-powered operation

### 🔍 Reverse Engineering Toolkit
- **BLE Scanner & Explorer** - Discover services, characteristics, and descriptors
- **Protocol Recorder** - Capture and analyze communication sessions
- **Packet Analysis** - Rich terminal UI with hex viewer, diff tools, and entropy analysis
- **Image Tools** - Convert between bitmap formats for display testing
- **Flash Utilities** - Backup, restore, and analyze firmware images

### 🛠️ Development Tools
- **Cross-compilation Support** - ARM Cortex-M toolchain integration
- **CMake Build System** - Modern, configurable build infrastructure
- **Python Tooling** - Complete suite of utilities for development and testing
- **Rich Terminal UI** - Beautiful, functional command-line interfaces

## 🧰 Hardware

**Device:** SES-imagotag E300 Electronic Shelf Label
**Model:** EDB2-0210-A
**SoC:** Qualcomm QCC710 BLE
**Display:** 248×128 monochrome E-Ink
**Battery:** CR2477 coin cell (3V)

## 📁 Repository Structure

```
SES-imagotag/
├── README.md                 # This file
├── LICENSE                   # MIT License
├── CHANGELOG.md             # Version history
├── ROADMAP.md               # Project roadmap
├── requirements.txt         # Python dependencies
├── pyproject.toml          # Python project configuration
│
├── docs/                    # Comprehensive documentation
├── sdk/                     # Software Development Kit
├── firmware/                # Firmware source code
├── tools/                   # Python tools and utilities
├── python/                  # Python libraries
├── captures/               # Sample protocol captures
├── images/                 # Display images and bitmaps
├── logs/                   # Session logs
└── tests/                  # Unit and integration tests
```

## 🚀 Getting Started

### Prerequisites

1. **Python 3.12+** with pip
2. **ARM Cortex-M Toolchain** (gcc-arm-none-eabi)
3. **OpenOCD** for debugging (optional)
4. **Segger J-Link** or compatible debugger (optional)

### Quick Start

```bash
# Clone the repository
git clone https://github.com/Night-Traders-Dev/SES-imagotag.git
cd SES-imagotag

# Install Python dependencies
pip install -r requirements.txt

# Build the firmware
mkdir build && cd build
cmake ..
make

# Explore BLE services on your device
python -m tools.ble_scanner
```

### Python Environment Setup

```bash
# Create virtual environment (recommended)
python -m venv venv
source venv/bin/activate  # On Windows: venv\Scripts\activate

# Install all dependencies
pip install -r requirements.txt

# Install in development mode
pip install -e .
```

## 🛠️ Tool Usage

### Reverse Engineering

```bash
# Scan for BLE devices
python tools/ble_scanner.py

# Explore services on a specific device
python tools/ble_console.py --device <MAC>

# Record a communication session
python tools/protocol_logger.py --device <MAC> --output session.json

# Convert images for display testing
python tools/image_converter.py image.png --output image.bin
```

### Firmware Development

```bash
# Build firmware
cd firmware
mkdir build && cd build
cmake ..
make

# Flash to device (requires debugger)
make flash

# Generate documentation
make docs
```

## 📚 Documentation

Complete documentation is available in the [`docs/`](docs/) directory:

- **[Architecture](docs/architecture.md)** - System architecture and design principles
- **[Hardware](docs/hardware.md)** - Hardware specifications and pinouts
- **[Display](docs/display.md)** - E-Ink display driver documentation
- **[BLE](docs/ble.md)** - Bluetooth Low Energy stack and services
- **[Flashing](docs/flashing.md)** - Firmware flashing instructions
- **[Reverse Engineering](docs/reverse_engineering.md)** - RE workflow and tools
- **[Memory Map](docs/memory.md)** - Memory layout and regions
- **[SDK Notes](docs/sdk_notes.md)** - SDK usage and examples

## 🔧 Development Workflow

### 1. Hardware Discovery
- Use `ble_scanner.py` to identify device characteristics
- Record factory firmware behavior with `protocol_logger.py`
- Analyze captured data with packet analysis tools

### 2. Firmware Development
- Implement hardware drivers in `firmware/drivers/`
- Add BLE services in `firmware/middleware/ble/`
- Create applications in `firmware/app/`

### 3. Testing & Validation
- Run unit tests: `pytest tests/`
- Test display with sample images
- Validate BLE communication

## ⚠️ Important Notes

### Hardware Risks
**⚠️ WARNING:** Modifying firmware on the SES-imagotag E300 carries risks:
- May void warranty
- Could permanently brick the device
- Battery drain may increase
- Display may be damaged with incorrect voltages

**Only proceed if you accept these risks and own the hardware.**

### Proprietary Information
This project does **NOT** include:
- Proprietary Qualcomm SDK APIs
- Undocumented register definitions
- Factory firmware binaries
- Encryption keys
- Proprietary protocol implementations

Instead, we provide:
- Clean abstraction layers
- Documented interfaces
- Modular architecture
- Tools for discovery and analysis

## 🤝 Contributing

Contributions are welcome! Please see [CONTRIBUTING.md](docs/contributing.md) for guidelines.

1. Fork the repository
2. Create a feature branch: `git checkout -b feature-name`
3. Commit your changes: `git commit -am 'Add feature'`
4. Push to the branch: `git push origin feature-name`
5. Submit a pull request

## 📄 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- **SES-imagotag** for manufacturing the E300 hardware
- **Qualcomm** for the QCC710 BLE SoC
- **The open-source hardware community** for inspiration and tools
- **All contributors** who help make this project possible

## 📞 Support

- **Issues:** [GitHub Issues](https://github.com/Night-Traders-Dev/SES-imagotag/issues)
- **Discussions:** [GitHub Discussions](https://github.com/Night-Traders-Dev/SES-imagotag/discussions)
- **Documentation:** [docs/](docs/)

---

**Disclaimer:** This project is for educational and research purposes. Use at your own risk. The authors are not responsible for any damage to hardware or violations of terms of service.