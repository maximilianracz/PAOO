#!/bin/bash
# Compilare manuala fara CMake - Linux/Mac/WSL
# Tema 2 - Effective C++ Items 10, 11, 12

set -e

# Culori
GREEN='\033[0;32m'
RED='\033[0;31m'
CYAN='\033[0;36m'
NC='\033[0m'

echo -e "${CYAN}"
echo "╔════════════════════════════════════════════════════════════════╗"
echo "║  Compilare Manuala - Tema 2 (fara CMake)                      ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo -e "${NC}"

echo "Verificare compilator g++..."
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}✗ Eroare: g++ nu este instalat!${NC}"
    echo ""
    echo "Pentru a instala g++:"
    echo "  Ubuntu/Debian:  sudo apt install g++"
    echo "  Fedora:         sudo dnf install gcc-c++"
    echo "  macOS:          xcode-select --install"
    exit 1
fi

echo -e "${GREEN}✓ g++ gasit!${NC}"
echo ""

echo "Compilare proiect..."
echo "═══════════════════════════════════════════════════════════════"
echo ""

g++ -std=c++11 -Isrc -o tema2 \
    src/main_database.cpp \
    src/DatabaseConnection.cpp \
    src/SecureDatabaseConnection.cpp

echo ""
echo -e "${GREEN}✓ Compilare reusita!${NC}"
echo ""

echo "Rulare program..."
echo "═══════════════════════════════════════════════════════════════"
echo ""

./tema2

echo ""
echo -e "${CYAN}╔════════════════════════════════════════════════════════════════╗${NC}"
echo -e "${CYAN}║                  🎉 Finalizat!                                 ║${NC}"
echo -e "${CYAN}╚════════════════════════════════════════════════════════════════╝${NC}"
echo ""



