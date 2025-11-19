# Changelog

All notable changes to the CM5 Peripheral Verification Tool will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- Initial production-ready release
- Complete implementation of all 11 peripheral testers:
  - CPU (performance benchmarking, temperature monitoring)
  - GPIO (digital I/O, PWM, I2C, SPI, UART)
  - GPU (graphics processing validation)
  - Memory (RAM integrity testing)
  - Storage (eMMC/SD card validation)
  - Display (HDMI output testing)
  - Camera (CSI-2 interface validation)
  - USB (host/device testing)
  - Networking (Ethernet/WiFi validation)
  - Power (voltage monitoring, fan control)
  - Form Factor (physical interface validation)
- Comprehensive documentation with Doxygen
- Unit testing framework with Google Test
- CI/CD workflows for automated testing and releases
- Build scripts for easy compilation and installation
- CONTRIBUTING.md with detailed development guidelines

### Changed
- Cleaned up project structure (removed legacy src/ directory)
- Updated all CMake configurations for production
- Enhanced .gitignore with comprehensive patterns
- Improved build scripts with better error handling and options
- Updated README.md to remove conflicting content

### Removed
- Legacy sample_cmake_project references
- Empty libs/physical directory
- Misplaced config file from project root

## [1.0.0] - 2025-11-17

### Added
- Initial release of CM5 Peripheral Verification Tool
- Support for Raspberry Pi Compute Module 5 hardware
- Modular architecture with PIMPL pattern
- Short test and monitoring test modes
- Command-line interface for flexible testing
- MIT License

[Unreleased]: https://github.com/Soccentric/raspberry-pi-compute-module-5-hardware-peripherals-verification-tool/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/Soccentric/raspberry-pi-compute-module-5-hardware-peripherals-verification-tool/releases/tag/v1.0.0
