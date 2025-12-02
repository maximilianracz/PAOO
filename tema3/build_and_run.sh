#!/bin/bash

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

echo -e "${BLUE}╔══════════════════════════════════════════════════════════════╗${NC}"
echo -e "${BLUE}║                                                              ║${NC}"
echo -e "${BLUE}║          PAOO Tema 3: RAII and Resource Management          ║${NC}"
echo -e "${BLUE}║                                                              ║${NC}"
echo -e "${BLUE}║  Item 13: Use objects to manage resources                   ║${NC}"
echo -e "${BLUE}║  Item 14: Think carefully about copying behavior            ║${NC}"
echo -e "${BLUE}║                                                              ║${NC}"
echo -e "${BLUE}╚══════════════════════════════════════════════════════════════╝${NC}"
echo ""

# Create build directory
echo -e "${YELLOW}[1/4] Creating build directory...${NC}"
if [ ! -d "build" ]; then
    mkdir build
    echo -e "${GREEN}✓ Build directory created${NC}"
else
    echo -e "${GREEN}✓ Build directory already exists${NC}"
fi
echo ""

# Navigate to build directory
cd build

# Configure with CMake
echo -e "${YELLOW}[2/4] Configuring with CMake...${NC}"
cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo -e "${RED}✗ CMake configuration failed!${NC}"
    exit 1
fi
echo -e "${GREEN}✓ CMake configuration successful${NC}"
echo ""

# Build the project
echo -e "${YELLOW}[3/4] Building the project...${NC}"
cmake --build . --config Release
if [ $? -ne 0 ]; then
    echo -e "${RED}✗ Build failed!${NC}"
    exit 1
fi
echo -e "${GREEN}✓ Build successful${NC}"
echo ""

# Run the executable
echo -e "${YELLOW}[4/4] Running the executable...${NC}"
echo -e "${BLUE}══════════════════════════════════════════════════════════════${NC}"
echo ""

if [ -f "bin/tema3" ]; then
    ./bin/tema3
elif [ -f "bin/tema3.exe" ]; then
    ./bin/tema3.exe
else
    echo -e "${RED}✗ Executable not found!${NC}"
    exit 1
fi

echo ""
echo -e "${BLUE}══════════════════════════════════════════════════════════════${NC}"
echo -e "${GREEN}✓ Execution completed${NC}"

