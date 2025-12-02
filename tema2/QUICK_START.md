# 🚀 Quick Start - Tema 2

## Rulare Rapidă

### Metoda 1: Cu CMake (Recomandat)

**Windows:**
```cmd
cd "C:\Users\maxim\Desktop\PAOO\PAOO\tema2"
.\build_and_run.bat
```

**Linux/Mac/Git Bash:**
```bash
cd tema2
./build_and_run.sh
```

### Metoda 2: Fără CMake (Compilare Directă cu g++)

**Dacă CMake nu este instalat**, folosește scripturile de compilare manuală:

**Windows:**
```cmd
.\build_manual.bat
```

**Linux/Mac/Git Bash:**
```bash
chmod +x build_manual.sh
./build_manual.sh
```

**Sau compileaza manual direct:**
```bash
# Windows
g++ -std=c++11 -Isrc -o tema2.exe src/main_database.cpp src/DatabaseConnection.cpp src/SecureDatabaseConnection.cpp
tema2.exe

# Linux/Mac
g++ -std=c++11 -Isrc -o tema2 src/main_database.cpp src/DatabaseConnection.cpp src/SecureDatabaseConnection.cpp
./tema2
```

## Ce vei vedea?

Programul demonstrează **Items 10, 11, 12** din Effective C++ prin intermediul unui sistem de conexiuni la baze de date:

1. **Item 10**: Înlănțuirea asignărilor (`db1 = db2 = db3`)
2. **Item 11**: Self-assignment safety (`obj = obj`)
3. **Item 12**: Copierea completă în clase derivate
4. **Bonus**: Scenariu real de migrare bază de date

## Opțiuni

```bash
# Exemplul palpabil (Database) - RECOMANDAT
.\build_and_run.bat

# Exemplul original (Resource)
.\build_and_run.bat --original

# Ambele exemple
.\build_and_run.bat --all

# Clean build
.\build_and_run.bat --clean
```

## Fișiere Importante

- **`README_DATABASE.md`** - Explicații detaliate despre exemplul palpabil
- **`README.md`** - Documentația originală
- **`src/main_database.cpp`** - Program principal (exemplul nou)
- **`src/main.cpp`** - Program original

## ⚠️ Probleme?

### "cmake is not recognized" sau "g++ is not recognized"

**Cauză**: Nu ai instalat compilatorul C++ sau CMake.

**Soluție rapidă**: Citește **[INSTALARE.md](INSTALARE.md)** pentru instrucțiuni detaliate.

**Soluții pe scurt**:

1. **WSL (Recomandat pentru Windows)**:
   ```powershell
   wsl --install
   # După repornire și setup Ubuntu:
   sudo apt install g++ cmake
   cd /mnt/c/Users/maxim/Desktop/PAOO/PAOO/tema2
   ./build_manual.sh
   ```

2. **MSYS2** (https://www.msys2.org/):
   ```bash
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake
   ```

3. **MinGW-w64** (https://winlibs.com/):
   - Descarcă, extrage, adaugă la PATH

Vezi **[INSTALARE.md](INSTALARE.md)** pentru ghid complet!

### Scriptul nu rulează (Linux/Mac)
```bash
chmod +x build_manual.sh
./build_manual.sh
```

## 📚 Pentru Mai Multe Detalii

Citește **`README_DATABASE.md`** pentru:
- Explicații detaliate despre fiecare Item
- Comparații cod bun vs. cod greșit
- De ce exemplul e "palpabil"
- FAQ și tips & tricks

