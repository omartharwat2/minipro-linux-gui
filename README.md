# Minipro GUI - Vartoulo Edition

[![Linux CI](https://github.com/vartoulo/minipro-linux-gui/actions/workflows/linux.yml/badge.svg)](https://github.com/vartoulo/minipro-linux-gui/actions/workflows/linux.yml)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

A professional, high-performance Qt6 graphical user interface for the `minipro` open-source chip programmer backend. This edition features an intuitive overhaul designed for engineers and hobbyists alike.

![Application Screenshot](res/screenshot.png)

## Features

- **Interactive Hex Editor**: View and modify buffer data in real-time.
- **ZIF Socket Visualization**: Dynamic 40-pin ZIF socket view that adjusts based on the selected chip.
- **Smart Device Detection**: Automatic detection of connected programmers (TL866, T48, T56, etc.).
- **Comprehensive Chip Support**: Leverage the vast library of supported devices from the `minipro` backend.
- **Programming Essentials**: Load, Save, Read, Write, Verify, Erase, and Blank Check functions.
- **Advanced Options**: SPI Clock control, Pin Detection, and Unprotect features.

## Prerequisites

Before using this GUI, you **must** have the `minipro` CLI tools installed on your system.

- **Backend**: [David Griffith's minipro](https://gitlab.com/DavidGriffith/minipro/)
- **Libraries**: Qt 6.2+, CMake 3.22+, Ninja Build

### Install Dependencies (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential ninja-build cmake libgl1-mesa-dev qt6-base-dev -y
```

## Quick Start

1. **Clone the repository**:
   ```bash
   git clone https://github.com/vartoulo/minipro-linux-gui.git
   cd minipro-linux-gui
   ```

2. **Build and Run**:
   Use the provided build script for an automated setup:
   ```bash
   chmod +x build.sh
   ./build.sh
   ```

3. **Install to System (Optional)**:
   ```bash
   cd cmake-build-minsizerel
   sudo make install
   ```

## Hardware Compatibility
This GUI supports all programmers handled by the `minipro` backend, including:
- **TL866A / TL866CS**
- **TL866II Plus**
- **T48 / T56**

## Contributing
Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines on how to get started.

## Credits
This project is a frontend wrapper for the excellent work done by **David Griffith** and the `minipro` community. You can find the backend source code here: [GitLab - DavidGriffith/minipro](https://gitlab.com/DavidGriffith/minipro/).

## Owner
**Omar Tharwat** (Vartoulo Inc. Owner)
- **Location**: Egypt
- **Website**: [vartoulo.com](https://vartoulo.com)
- **Contact**: Whatsapp [+201004992967](https://wa.me/201004992967)

## License
Copyright (c) 2026 Omar Tharwat. All rights reserved.
Refer to the [LICENSE](LICENSE) file for more information.
