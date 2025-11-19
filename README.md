# Raspberry Pi Compute Module 5 Hardware Peripheral Verification Tool

## Overview
**Raspberry Pi CM5 Peripheral Verification Tool** is a comprehensive CMake-based C++ testing framework designed to verify and monitor all hardware peripherals on the Raspberry Pi Compute Module 5. The tool provides both short verification tests and extended monitoring capabilities for each peripheral, ensuring complete hardware validation.

## Purpose & Motivation
The Raspberry Pi Compute Module 5 features a wide array of hardware peripherals including CPU, GPU, memory, storage, display, camera, USB, networking, GPIO, and power management systems. Comprehensive testing of these peripherals is crucial for:

- Hardware validation during development
- Quality assurance in production
- Debugging hardware-related issues
- Performance monitoring and diagnostics
- Ensuring system stability over time

This tool addresses the need for systematic, automated testing of all CM5 peripherals with professional-grade C++ implementation and extensive documentation.

## Key Features
- **Modular Architecture** – Each peripheral has its own library and test suite
- **Dual Testing Modes** – Short verification tests and extended monitoring
- **Comprehensive Coverage** – Tests all major CM5 hardware peripherals
- **Professional Code Quality** – Full Doxygen documentation, modern C++17, PIMPL pattern
- **CMake Build System** – Cross-platform build configuration with testing support
- **Extensible Framework** – Easy to add new peripherals and test cases
- **Command-Line Interface** – Flexible CLI for individual or batch testing

## Supported Peripherals

| Peripheral | Status | Short Test | Monitoring | Description |
|------------|--------|------------|------------|-------------|
| **CPU** | ✅ Implemented | Core validation, benchmarking, temperature | Temperature stability | CPU performance and thermal monitoring |
| **GPIO** | ✅ Implemented | Digital I/O, PWM, I2C, SPI, UART | Signal stability | General-purpose I/O and communication interfaces |
| **GPU** | ✅ Implemented | OpenGL/Vulkan tests | Performance monitoring | Graphics processing unit validation |
| **Memory** | ✅ Implemented | RAM testing, ECC validation | Memory integrity | System memory verification |
| **Storage** | ✅ Implemented | eMMC/SD card tests | Wear monitoring | Storage device validation |
| **Display** | ✅ Implemented | HDMI output tests | Display stability | Video output verification |
| **Camera** | ✅ Implemented | CSI-2 interface tests | Image capture validation | Camera module testing |
| **USB** | ✅ Implemented | Device enumeration, data transfer | Connection stability | USB host/device testing |
| **Networking** | ✅ Implemented | Ethernet/WiFi tests | Bandwidth monitoring | Network interface validation |
| **Power** | ✅ Implemented | Voltage monitoring, fan control | Power stability | Power management testing |
| **Form Factor** | ✅ Implemented | Physical interface validation | Mechanical stability | Form factor compliance testing |

## Architecture

### Core Components
- **PeripheralTester** – Abstract base class defining the testing interface
- **TestReport** – Structured test results with timing and diagnostic information
- **Modular Libraries** – Each peripheral implemented as a separate static library
- **Main Application** – CLI orchestrator for running tests across all peripherals

### Testing Framework
- **Short Tests** – Quick verification (seconds) of peripheral functionality
- **Monitoring Tests** – Extended testing (minutes/hours) for stability validation
- **Automated Reporting** – Detailed results with pass/fail status and diagnostics

## Getting Started

### Prerequisites
- Linux system (Raspberry Pi OS recommended for full hardware access)
- CMake ≥ 3.20
- GCC ≥ 9.0 with C++17 support
- Doxygen (for documentation generation)
- Google Test (automatically downloaded via FetchContent)

### Quick Start with Build Scripts
```bash
# Clone the repository
git clone https://github.com/Soccentric/raspberry-pi-compute-module-5-hardware-peripherals-verification-tool.git
cd raspberry-pi-compute-module-5-hardware-peripherals-verification-tool

# Build the project (creates optimized Release build)
./scripts/build.sh

# Run all tests
./scripts/test.sh

# Install system-wide (requires sudo)
sudo ./scripts/install.sh
```

### Manual Build & Install
```bash
# Create build directory
mkdir build && cd build

# Configure the project
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build all components
make -j$(nproc)

# Run tests
ctest --output-on-failure

# Generate documentation (optional)
make doxygen

# Install (requires sudo)
sudo make install
```

### Usage Examples

#### List Available Peripherals
```bash
cm5_peripheral_test_app --list
```

#### Run All Short Tests
```bash
cm5_peripheral_test_app --all-short
```

#### Run Individual Peripheral Tests
```bash
# CPU tests
cm5_peripheral_test_app --cpu-short
cm5_peripheral_test_app --cpu-monitor 300

# GPIO tests
cm5_peripheral_test_app --gpio-short
cm5_peripheral_test_app --gpio-monitor 60

# Camera tests
cm5_peripheral_test_app --camera-short
cm5_peripheral_test_app --camera-monitor 60

# All peripherals support both --<peripheral>-short and --<peripheral>-monitor <seconds>
```

#### Run Monitoring Tests
```bash
# Monitor all peripherals for 10 minutes
cm5_peripheral_test_app --all-monitor 600
```

## Project Structure
```
raspberry-pi-compute-module-5-hardware-peripherals-verification-tool/
├── .github/workflows/          # CI/CD automation
│   ├── ci.yml                 # Continuous integration
│   └── release.yml            # Automated releases
├── app/                        # Main application
│   ├── CMakeLists.txt
│   └── main.cpp               # CLI orchestrator
├── docs/                       # Documentation
│   ├── CMakeLists.txt
│   └── Doxyfile.in            # Doxygen configuration
├── include/                    # Public headers (12 files)
│   ├── peripheral_tester.h    # Base testing interface
│   ├── cpu_tester.h           # CPU peripheral
│   ├── gpio_tester.h          # GPIO peripheral
│   ├── camera_tester.h        # Camera peripheral
│   ├── gpu_tester.h           # GPU peripheral
│   ├── memory_tester.h        # Memory peripheral
│   ├── storage_tester.h       # Storage peripheral
│   ├── display_tester.h       # Display peripheral
│   ├── usb_tester.h           # USB peripheral
│   ├── networking_tester.h    # Networking peripheral
│   ├── power_tester.h         # Power peripheral
│   └── form_factor_tester.h   # Form factor peripheral
├── libs/                       # Peripheral libraries (11 modules)
│   ├── cpu/                   # CPU testing library
│   ├── gpio/                  # GPIO testing library
│   ├── camera/                # Camera testing library
│   ├── gpu/                   # GPU testing library
│   ├── memory/                # Memory testing library
│   ├── storage/               # Storage testing library
│   ├── display/               # Display testing library
│   ├── usb/                   # USB testing library
│   ├── networking/            # Networking testing library
│   ├── power/                 # Power testing library
│   └── form_factor/           # Form factor testing library
├── scripts/                    # Build and automation scripts
│   ├── build.sh               # Production build script
│   ├── test.sh                # Test execution script
│   ├── format.sh              # Code formatting script
│   └── install.sh             # Installation script
├── tests/                      # Unit tests (11 test suites)
│   ├── cpu/                   # CPU unit tests
│   ├── gpio/                  # GPIO unit tests
│   ├── camera/                # Camera unit tests
│   ├── gpu/                   # GPU unit tests
│   ├── memory/                # Memory unit tests
│   ├── storage/               # Storage unit tests
│   ├── display/               # Display unit tests
│   ├── usb/                   # USB unit tests
│   ├── networking/            # Networking unit tests
│   ├── power/                 # Power unit tests
│   └── form_factor/           # Form factor unit tests
├── .clang-format              # Code formatting rules
├── .clang-tidy                # Static analysis configuration
├── .editorconfig              # Editor configuration
├── .gitignore                 # Git ignore patterns
├── CHANGELOG.md               # Version history
├── CMakeLists.txt             # Main build configuration
├── CMakePresets.json          # CMake build presets
├── CONTRIBUTING.md            # Developer guidelines
├── LICENSE                    # MIT License
├── PRODUCTION_CHECKLIST.md    # Production readiness verification
└── README.md                  # This file
```

## Development Status

### Completed (v1.0.0)
- ✅ **Project Architecture** – Modular CMake-based build system
- ✅ **Base Framework** – PeripheralTester interface with PIMPL pattern
- ✅ **All 11 Peripheral Implementations**:
  - ✅ CPU (benchmarking, temperature, multi-core)
  - ✅ GPIO (digital I/O, PWM, I2C, SPI, UART)
  - ✅ GPU (OpenGL/Vulkan validation)
  - ✅ Memory (RAM integrity, ECC)
  - ✅ Storage (eMMC/SD card validation)
  - ✅ Display (HDMI output verification)
  - ✅ Camera (CSI-2 interface validation)
  - ✅ USB (host/device functionality)
  - ✅ Networking (Ethernet/WiFi validation)
  - ✅ Power (voltage monitoring, fan control)
  - ✅ Form Factor (physical interface validation)
- ✅ **Complete Test Suite** – 11 GoogleTest-based test suites
- ✅ **Main Application** – Full CLI with all peripheral support
- ✅ **Documentation** – Doxygen, README, CONTRIBUTING, CHANGELOG
- ✅ **CI/CD** – GitHub Actions for testing and releases
- ✅ **Build Scripts** – Production-ready build, test, format, install scripts
- ✅ **Code Quality** – clang-format, clang-tidy, EditorConfig
- ✅ **Packaging** – DEB and TGZ package generation via CPack

### Production Ready ✅
All peripherals implemented, tested, and ready for production use!

## Contributing
Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for detailed guidelines.

The project follows these development practices:

1. **Code Style** – Modern C++17 with RAII, PIMPL pattern, comprehensive error handling
2. **Documentation** – Complete Doxygen comments for all public APIs
3. **Testing** – Unit tests required for all new functionality (GoogleTest)
4. **Modularity** – Each peripheral is a separate library with its own tests
5. **Code Formatting** – Use `./scripts/format.sh` before committing
6. **CI/CD** – All PRs must pass automated tests

### Quick Development Workflow
```bash
# Format code
./scripts/format.sh

# Build
./scripts/build.sh

# Run tests
./scripts/test.sh

# Create a pull request
git checkout -b feature/my-feature
git add .
git commit -m "Add feature"
git push origin feature/my-feature
```

## API Reference

### PeripheralTester Interface
```cpp
class PeripheralTester {
public:
    virtual ~PeripheralTester() = default;
    virtual TestReport short_test() = 0;
    virtual TestReport monitor_test(std::chrono::seconds duration) = 0;
    virtual std::string get_peripheral_name() const = 0;
    virtual bool is_available() const = 0;
};
```

### Test Results
```cpp
enum class TestResult { SUCCESS, FAILURE, NOT_SUPPORTED, TIMEOUT, SKIPPED };

struct TestReport {
    TestResult result;
    std::string peripheral_name;
    std::chrono::milliseconds duration;
    std::string details;
    std::chrono::system_clock::time_point timestamp;
};
```

## License
This project is licensed under the **MIT License** – see the `LICENSE` file for details.

## Links & Resources
- **Repository**: [GitHub](https://github.com/Soccentric/raspberry-pi-compute-module-5-hardware-peripherals-verification-tool)
- **Issues**: [GitHub Issues](https://github.com/Soccentric/raspberry-pi-compute-module-5-hardware-peripherals-verification-tool/issues)
- **Documentation**: Build with `make doxygen` in build directory
- **Contributing**: See [CONTRIBUTING.md](CONTRIBUTING.md)
- **Changelog**: See [CHANGELOG.md](CHANGELOG.md)

## Contact
- **Author**: Sandesh Ghimire
- **Organization**: Soccentric LLC
- **Email**: sandesh@soccentric.com

## Acknowledgments
Built with modern C++17, CMake, GoogleTest, and Doxygen. Designed specifically for the Raspberry Pi Compute Module 5 hardware platform.

---

**Status**: ✅ Production Ready v1.0.0 | **License**: MIT | **Platform**: Raspberry Pi CM5  
*Ensuring hardware reliability through comprehensive testing.*

