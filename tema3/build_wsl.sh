#!/bin/bash
# Special build script for WSL users
# This matches the setup used in tema2

echo "╔══════════════════════════════════════════════════════════════╗"
echo "║                                                              ║"
echo "║          PAOO Tema 3 - WSL Build Script                     ║"
echo "║                                                              ║"
echo "╚══════════════════════════════════════════════════════════════╝"
echo ""

# Check if we're in WSL
if grep -qi microsoft /proc/version 2>/dev/null; then
    echo "✓ Running in WSL environment"
else
    echo "⚠ Not detected as WSL, but continuing anyway..."
fi
echo ""

# Check for required tools
echo "Checking dependencies..."
command -v cmake >/dev/null 2>&1 || { echo "✗ CMake not found. Install with: sudo apt install cmake"; exit 1; }
command -v g++ >/dev/null 2>&1 || { echo "✗ g++ not found. Install with: sudo apt install build-essential"; exit 1; }
echo "✓ All dependencies found"
echo ""

# Create and navigate to build directory
echo "[1/4] Setting up build directory..."
rm -rf build
mkdir build
cd build
echo "✓ Build directory ready"
echo ""

# Configure
echo "[2/4] Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo "✗ Configuration failed!"
    exit 1
fi
echo "✓ Configuration successful"
echo ""

# Build
echo "[3/4] Building..."
make -j$(nproc)
if [ $? -ne 0 ]; then
    echo "✗ Build failed!"
    exit 1
fi
echo "✓ Build successful"
echo ""

# Run
echo "[4/4] Running executable..."
echo "══════════════════════════════════════════════════════════════"
echo ""

if [ -f "bin/tema3" ]; then
    ./bin/tema3
else
    echo "✗ Executable not found!"
    exit 1
fi

echo ""
echo "══════════════════════════════════════════════════════════════"
echo "✓ Completed successfully"

