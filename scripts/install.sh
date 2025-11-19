#!/bin/bash
set -e

# CM5 Peripheral Verification Tool - Installation Script
echo "Installing CM5 Peripheral Verification Tool..."

# Check if build directory exists
if [ ! -d "build" ]; then
    echo "Error: Build directory not found. Please run ./scripts/build.sh first."
    exit 1
fi

# Check for root privileges
if [ "$EUID" -ne 0 ]; then 
    echo "This script requires root privileges. Please run with sudo."
    exit 1
fi

# Install
cd build
make install

echo ""
echo "Installation complete!"
echo ""
echo "The cm5_peripheral_test_app has been installed to /usr/local/bin/"
echo "You can now run: cm5_peripheral_test_app --help"
