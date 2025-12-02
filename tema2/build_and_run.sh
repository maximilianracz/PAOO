#!/bin/bash

# Script pentru build și run automat cu CMake
# Tema 2 - Effective C++ Items 10, 11, 12

set -e  # Oprește execuția la prima eroare

# Culori pentru output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Banner
echo -e "${CYAN}"
echo "╔════════════════════════════════════════════════════════════════╗"
echo "║                                                                ║"
echo "║     🚀 Build & Run Script - Tema 2 PAOO                       ║"
echo "║     📚 Effective C++ Items 10, 11, 12                         ║"
echo "║                                                                ║"
echo "╚════════════════════════════════════════════════════════════════╝"
echo -e "${NC}"

# Director curent
SCRIPT_DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"
cd "$SCRIPT_DIR"

echo -e "${YELLOW}📂 Working directory: ${SCRIPT_DIR}${NC}\n"

# Funcție pentru clean build
clean_build() {
    echo -e "${YELLOW}🧹 Curățare build anterior...${NC}"
    if [ -d "build" ]; then
        rm -rf build
        echo -e "${GREEN}   ✓ Build anterior șters${NC}"
    else
        echo -e "${BLUE}   ℹ Nu există build anterior${NC}"
    fi
    echo ""
}

# Parse argumente
CLEAN=false

for arg in "$@"; do
    case $arg in
        --clean|-c)
            CLEAN=true
            shift
            ;;
        --help|-h)
            echo "Utilizare: $0 [opțiuni]"
            echo ""
            echo "Opțiuni:"
            echo "  --clean, -c        Curăță build-ul anterior înainte de rebuild"
            echo "  --help, -h         Afișează acest mesaj"
            echo ""
            echo "Exemple:"
            echo "  $0                 # Rulează programul"
            echo "  $0 --clean         # Clean build + rulare"
            exit 0
            ;;
    esac
done

# Clean dacă e necesar
if [ "$CLEAN" = true ]; then
    clean_build
fi

# Step 1: Configurare CMake
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo -e "${PURPLE}Step 1/3: 🔧 Configurare CMake${NC}"
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo ""

if cmake -S . -B build; then
    echo -e "${GREEN}✓ Configurare CMake reușită!${NC}\n"
else
    echo -e "${RED}✗ Eroare la configurarea CMake!${NC}"
    exit 1
fi

# Step 2: Compilare
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo -e "${PURPLE}Step 2/3: 🔨 Compilare proiect${NC}"
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo ""

if cmake --build build; then
    echo -e "${GREEN}✓ Compilare reușită!${NC}\n"
else
    echo -e "${RED}✗ Eroare la compilare!${NC}"
    exit 1
fi

# Step 3: Rulare
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo -e "${PURPLE}Step 3/3: ▶️  Rulare program${NC}"
echo -e "${PURPLE}═══════════════════════════════════════════════════════════════${NC}"
echo ""

echo -e "${CYAN}🎯 Rulare Tema 2 - Database Connection Example${NC}\n"
if cmake --build build --target run; then
    echo -e "\n${GREEN}✓ Programul a rulat cu succes!${NC}"
else
    echo -e "\n${RED}✗ Eroare la rularea programului!${NC}"
    exit 1
fi

# Footer
echo ""
echo -e "${CYAN}╔════════════════════════════════════════════════════════════════╗${NC}"
echo -e "${CYAN}║                  🎉 Toate operațiile finalizate!               ║${NC}"
echo -e "${CYAN}╚════════════════════════════════════════════════════════════════╝${NC}"
echo ""

# Informații utile
echo -e "${BLUE}📝 Informații utile:${NC}"
echo -e "   • Executabile: ${GREEN}build/bin/${NC}"
echo -e "   • Fișiere obiect: ${GREEN}build/CMakeFiles/${NC}"
echo -e "   • Pentru clean build: ${YELLOW}$0 --clean${NC}"
echo -e "   • Pentru help: ${YELLOW}$0 --help${NC}"
echo ""

