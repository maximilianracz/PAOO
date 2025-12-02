# Ghid de Instalare - PAOO Tema 3

## Cerințe Sistem

### Software Necesar
- **Compilator C++**: GCC 7+, Clang 5+, MSVC 2017+, sau orice compilator cu suport C++14
- **CMake**: Versiunea 3.10 sau mai nouă
- **Sistem de operare**: Windows, Linux, sau macOS

## Metode de Instalare și Rulare

### 🔵 Metoda 1: WSL (Windows Subsystem for Linux) - RECOMANDAT

Dacă ai folosit WSL pentru tema2, folosește aceeași metodă:

#### Pași:

1. **Deschide terminal WSL** (Ubuntu, Debian, etc.)

2. **Navighează la directorul tema3:**
```bash
cd /mnt/c/Users/maxim/Desktop/PAOO/PAOO/tema3
```

3. **Dă permisiuni de execuție script-ului:**
```bash
chmod +x build_wsl.sh
```

4. **Rulează script-ul:**
```bash
./build_wsl.sh
```

#### Instalare dependențe (dacă e necesar):
```bash
sudo apt update
sudo apt install build-essential cmake
```

---

### 🔴 Metoda 2: Windows Nativ (fără WSL)

#### Varianta A: Folosind CMake instalat pe Windows

1. **Instalează CMake pentru Windows:**
   - Descarcă de la: https://cmake.org/download/
   - Alege "Windows x64 Installer"
   - La instalare, bifează "Add CMake to system PATH"

2. **Instalează un compilator C++:**
   - **MinGW-w64**: https://www.mingw-w64.org/
   - SAU **Visual Studio** cu C++ tools

3. **Rulează script-ul:**
   - Deschide Command Prompt sau PowerShell
   - Navighează la `tema3`
   - Rulează: `build_and_run.bat`

#### Varianta B: Folosind Git Bash

1. **Instalează Git for Windows** (include Git Bash):
   - Descarcă de la: https://git-scm.com/download/win

2. **Deschide Git Bash**

3. **Navighează și rulează:**
```bash
cd /c/Users/maxim/Desktop/PAOO/PAOO/tema3
chmod +x build_and_run.sh
./build_and_run.sh
```

---

### 🟢 Metoda 3: Linux

#### Instalare dependențe:

**Ubuntu/Debian:**
```bash
sudo apt update
sudo apt install build-essential cmake
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc-c++ cmake make
```

**Arch Linux:**
```bash
sudo pacman -S base-devel cmake
```

#### Compilare și rulare:
```bash
cd tema3
chmod +x build_and_run.sh
./build_and_run.sh
```

---

### 🟡 Metoda 4: macOS

#### Instalare dependințe:

1. **Instalează Xcode Command Line Tools:**
```bash
xcode-select --install
```

2. **Instalează CMake** (prin Homebrew):
```bash
brew install cmake
```

#### Compilare și rulare:
```bash
cd tema3
chmod +x build_and_run.sh
./build_and_run.sh
```

---

## Compilare Manuală (Toate Platformele)

Dacă scripturile nu funcționează, poți compila manual:

### Pe Linux/macOS/WSL:
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
./bin/tema3
```

### Pe Windows (cu CMake în PATH):
```cmd
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
bin\Release\tema3.exe
```

---

## Verificare Instalare

### Verifică CMake:
```bash
cmake --version
```
Ar trebui să vezi versiunea ≥ 3.10

### Verifică compilatorul:

**Linux/macOS/WSL:**
```bash
g++ --version
```

**Windows:**
```cmd
g++ --version
# SAU
cl
```

---

## Rezolvarea Problemelor

### ❌ "cmake: command not found"

**Soluție:**
- Linux: `sudo apt install cmake`
- macOS: `brew install cmake`
- Windows: Descarcă de la cmake.org și adaugă în PATH

### ❌ "g++: command not found"

**Soluție:**
- Linux: `sudo apt install build-essential`
- macOS: `xcode-select --install`
- Windows: Instalează MinGW-w64 sau Visual Studio

### ❌ "Permission denied" pe script .sh

**Soluție:**
```bash
chmod +x build_and_run.sh
chmod +x build_wsl.sh
```

### ❌ Erori de compilare

**Soluție:**
1. Verifică versiunea compilatorului (trebuie să suporte C++14)
2. Șterge directorul build: `rm -rf build`
3. Încearcă din nou

---

## Structura Proiectului

După compilare, structura va fi:

```
tema3/
├── src/                    # Cod sursă
│   ├── main.cpp
│   ├── Investment.h/cpp
│   ├── Mutex.h/cpp
│   ├── item13_demo.cpp
│   └── item14_demo.cpp
├── build/                  # Fișiere generate (creat la compilare)
│   ├── bin/
│   │   └── tema3          # Executabil
│   └── ...
├── CMakeLists.txt         # Configurare CMake
├── build_and_run.sh       # Script Linux/Mac
├── build_and_run.bat      # Script Windows
├── build_wsl.sh           # Script special WSL
├── README.md              # Documentație detaliată
├── QUICK_START.md         # Ghid rapid
├── INSTALARE.md           # Acest fișier
└── START_HERE.txt         # Punct de start
```

---

## Utilizare

După compilare, programul va afișa un meniu interactiv:

```
╔══════════════════════════════════════════════════════════════╗
║                         MAIN MENU                            ║
╠══════════════════════════════════════════════════════════════╣
║  1. Item 13: RAII Demonstration                              ║
║  2. Item 14: Copying Behavior Demonstration                  ║
║  3. Run All Examples                                         ║
║  0. Exit                                                     ║
╚══════════════════════════════════════════════════════════════╝
```

**Recomandare:** Alege opțiunea 3 pentru a vedea toate exemplele!

---

## Suport

Dacă întâmpini probleme:

1. Citește `QUICK_START.md` pentru soluții rapide
2. Verifică `README.md` pentru documentație detaliată
3. Verifică că toate dependențele sunt instalate corect

---

**Succes la învățare! 🚀**

