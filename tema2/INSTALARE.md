# 📦 Ghid de Instalare - Tema 2

## Situație Curentă

Pentru a compila și rula proiectul, ai nevoie de unul dintre următoarele:
1. **CMake** + un compilator C++ (g++, Visual Studio, etc.)
2. Doar **g++** (fără CMake)

## ⚡ Soluții Rapide

### Opțiunea 1: Instalare în WSL (Recomandat pentru Windows)

WSL (Windows Subsystem for Linux) este cel mai simplu mod de a obține un mediu de dezvoltare complet:

```powershell
# 1. Instalează WSL (rulează în PowerShell ca Administrator)
wsl --install

# 2. Repornește computerul

# 3. După repornire, deschide "Ubuntu" din Start Menu

# 4. În Ubuntu WSL, instalează g++:
sudo apt update
sudo apt install g++ cmake

# 5. Navighează la proiect (Windows C:\ este în /mnt/c/):
cd /mnt/c/Users/maxim/Desktop/PAOO/PAOO/tema2

# 6. Rulează scriptul:
./build_manual.sh
# SAU cu CMake:
./build_and_run.sh
```

### Opțiunea 2: MSYS2 (Mediu Unix pe Windows)

1. **Descarcă MSYS2**: https://www.msys2.org/
2. **Instalează** (next, next, finish)
3. **Deschide "MSYS2 UCRT64"** din Start Menu
4. **Instalează g++ și CMake**:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake
   ```
5. **Navighează la proiect**:
   ```bash
   cd /c/Users/maxim/Desktop/PAOO/PAOO/tema2
   ```
6. **Rulează**:
   ```bash
   ./build_manual.sh
   # SAU
   ./build_and_run.sh
   ```

### Opțiunea 3: MinGW-w64

1. **Descarcă MinGW-w64**: https://www.mingw-w64.org/downloads/
2. **Sau folosește WinLibs**: https://winlibs.com/ (mai simplu!)
3. **Extrage** arhiva într-un folder (ex: `C:\mingw64`)
4. **Adaugă la PATH**:
   - Deschide "Edit the system environment variables"
   - Click "Environment Variables"
   - Sub "System variables", găsește "Path"
   - Click "Edit" → "New"
   - Adaugă: `C:\mingw64\bin` (sau unde ai extras)
   - Click OK la toate
5. **Deschide CMD NOU** și testează:
   ```cmd
   g++ --version
   ```
6. **Rulează scriptul**:
   ```cmd
   cd C:\Users\maxim\Desktop\PAOO\PAOO\tema2
   .\build_manual.bat
   ```

### Opțiunea 4: Visual Studio (cel mai mare download)

1. **Descarcă Visual Studio Community**: https://visualstudio.microsoft.com/
2. În installer, selectează: **"Desktop development with C++"**
3. Include: **CMake tools for Windows**
4. După instalare, deschide **"Developer Command Prompt for VS"**
5. Navighează la proiect:
   ```cmd
   cd C:\Users\maxim\Desktop\PAOO\PAOO\tema2
   ```
6. Compilează:
   ```cmd
   cl /EHsc /std:c++11 /Isrc src\main_database.cpp src\DatabaseConnection.cpp src\SecureDatabaseConnection.cpp /Fe:tema2.exe
   tema2.exe
   ```

### Opțiunea 5: Git Bash (dacă ai Git instalat)

Dacă ai deja Git for Windows instalat:

1. **Deschide Git Bash**
2. **Instalează g++ prin pachet manager** (nu e inclus default în Git Bash)
3. **SAU** instalează MinGW și adaugă la PATH
4. Apoi:
   ```bash
   cd /c/Users/maxim/Desktop/PAOO/PAOO/tema2
   ./build_manual.sh
   ```

## 🚀 După Instalare

Odată ce ai g++ sau CMake instalat, folosește:

### Cu CMake:
```bash
cd tema2
./build_and_run.sh         # Linux/Mac/WSL/MSYS2
.\build_and_run.bat        # Windows CMD/PowerShell
```

### Fără CMake (doar g++):
```bash
./build_manual.sh          # Linux/Mac/WSL/MSYS2
.\build_manual.bat         # Windows CMD/PowerShell
```

### Compilare Manuală Directă:
```bash
g++ -std=c++11 -Isrc -o tema2 src/main_database.cpp src/DatabaseConnection.cpp src/SecureDatabaseConnection.cpp
./tema2
```

## ✅ Verificare Instalare

Pentru a verifica ce ai instalat:

```bash
# Verifică g++
g++ --version

# Verifică CMake
cmake --version

# Verifică make (opțional)
make --version
```

## 🆘 Recomandarea Mea

**Pentru cei noi în C++ pe Windows:**
1. **Prima încercare**: WSL (cel mai simplu, mediu Linux complet)
2. **A doua încercare**: MSYS2 (mediu Unix pe Windows, ușor de folosit)
3. **A treia încercare**: MinGW-w64 din WinLibs (compilator simplu)

**Pentru cei cu experiență:**
- Visual Studio (dacă vrei un IDE complet)
- CMake + Visual Studio Compiler (pentru proiecte mari)

## 📝 Note

- Scripturile `build_and_run.*` funcționează DOAR cu CMake
- Scripturile `build_manual.*` funcționează cu g++ (fără CMake)
- Compilarea manuală directă funcționează oriunde e g++ instalat

## 💡 După ce instalezi

După ce ai instalat g++ sau CMake, **deschide un terminal NOU** (vechiul terminal nu va vedea noile comenzi).

Apoi rulează:
```bash
cd C:\Users\maxim\Desktop\PAOO\PAOO\tema2
.\build_manual.bat    # SAU ./build_manual.sh în WSL/MSYS2
```

---

**Succes!** 🎉 După instalare, programul va demonstra Items 10, 11, 12 din Effective C++ printr-un exemplu palpabil cu conexiuni la baze de date!



