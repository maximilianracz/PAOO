# 📚 Tema 2: Effective C++ Items 10, 11, 12

## 🎯 Exemplu Palpabil: Sistem de Conexiuni la Baze de Date

Demonstrație practică a conceptelor fundamentale din Effective C++ printr-un caz real de utilizare: gestionarea conexiunilor la baze de date.

---

## ⚡ START RAPID

### Ai g++ sau CMake instalat?

**DA** → Mergi la [QUICK_START.md](QUICK_START.md) și rulează:
```bash
.\build_manual.bat        # Windows (fără CMake)
./build_manual.sh         # Linux/Mac/WSL (fără CMake)
# SAU
.\build_and_run.bat       # Windows (cu CMake)
./build_and_run.sh        # Linux/Mac/WSL (cu CMake)
```

**NU** → Citește [INSTALARE.md](INSTALARE.md) pentru instalare g++/CMake

---

## 📖 Ce Demonstrează Acest Proiect?

### Item 10: Have assignment operators return a reference to `*this`
✅ **Permite înlănțuirea asignărilor**
```cpp
DatabaseConnection db1, db2, db3;
db1 = db2 = db3;  // Funcționează datorită Item 10!
```

### Item 11: Handle assignment to self in `operator=`
✅ **Previne coruperea datelor la self-assignment**
```cpp
DatabaseConnection db("localhost", 5432, "mydb");
db = db;  // Fără verificare → CRASH! Cu verificare → SAFE!
```

### Item 12: Copy all parts of an object
✅ **Clasele derivate TREBUIE să invoce funcțiile de bază**
```cpp
SecureDatabaseConnection(const SecureDatabaseConnection& other)
    : DatabaseConnection(other),  // ← CRITIC! Altfel, pierzi date
      username(...), password(...) { }
```

---

## 🏗️ Structura Claselor

### `DatabaseConnection` (Clasa de Bază)
Conexiune simplă la bază de date PostgreSQL:
- **Membrii dinamici**: `host`, `dbName` (char* alocat dinamic)
- **Membrii simpli**: `port`, `connected`, `connectionTime`, `connectionId`
- **Funcționalități**: `connect()`, `disconnect()`, `display()`

### `SecureDatabaseConnection` (Clasa Derivată)
Conexiune securizată cu SSL/TLS și autentificare:
- **Membrii dinamici**: `username`, `password` (char* alocat dinamic)
- **Membrii simpli**: `encryption` (SSL/TLS_v1_2/TLS_v1_3), `authenticated`, `securityLevel`
- **Funcționalități**: `authenticate()`, conexiune securizată

---

## 🚀 Metode de Rulare

### 1️⃣ Compilare Manuală (fără CMake) - **CEL MAI SIMPLU**

**Windows:**
```cmd
.\build_manual.bat
```

**Linux/Mac/WSL:**
```bash
chmod +x build_manual.sh
./build_manual.sh
```

**Sau direct cu g++:**
```bash
g++ -std=c++11 -Isrc -o tema2 src/main_database.cpp src/DatabaseConnection.cpp src/SecureDatabaseConnection.cpp
./tema2  # Linux/Mac
tema2.exe  # Windows
```

### 2️⃣ Cu CMake (Automat)

```bash
# Toate într-o comandă:
cmake -S . -B build && cmake --build build --target run

# SAU folosește scripturile:
.\build_and_run.bat       # Windows
./build_and_run.sh        # Linux/Mac/WSL
```

---

## 📂 Structura Proiectului

```
tema2/
├── src/
│   ├── DatabaseConnection.h           # Clasa de bază
│   ├── DatabaseConnection.cpp
│   ├── SecureDatabaseConnection.h     # Clasa derivată
│   ├── SecureDatabaseConnection.cpp
│   └── main_database.cpp              # Program principal cu teste
│
├── build/                             # Directory build (generat)
│
├── CMakeLists.txt                     # Configurare CMake
├── build_and_run.sh                   # Script automat cu CMake (Linux/Mac)
├── build_and_run.bat                  # Script automat cu CMake (Windows)
├── build_manual.sh                    # Script fără CMake (Linux/Mac)
├── build_manual.bat                   # Script fără CMake (Windows)
│
├── README.md                          # Acest fișier
├── QUICK_START.md                     # Ghid rapid de rulare
├── INSTALARE.md                       # Ghid instalare g++/CMake
└── README_DATABASE.md                 # Explicații detaliate Items 10, 11, 12
```

---

## 🎓 Output-ul Programului

Programul rulează 4 teste demonstrative:

1. **Item 10 Test**: Demonstrează înlănțuirea asignărilor
   ```cpp
   db1 = db2 = db3;  // Toate devin identice
   ```

2. **Item 11 Test**: Demonstrează siguranța self-assignment
   ```cpp
   secureDb = secureDb;  // Detectat și prevenit!
   ```

3. **Item 12 Test**: Demonstrează copierea completă în clase derivate
   - Copy constructor
   - Copy assignment operator
   - Verifică că TOATE datele (bază + derivată) sunt copiate

4. **Scenariu Real**: Migrare bază de date
   - Clonarea unei conexiuni de producție
   - Demonstrează toate conceptele împreună

---

## 📚 Documentație Detaliată

- **[QUICK_START.md](QUICK_START.md)** - Cum să rulezi (2 minute)
- **[INSTALARE.md](INSTALARE.md)** - Instalare g++/CMake (5-10 minute)
- **[README_DATABASE.md](README_DATABASE.md)** - Explicații detaliate despre fiecare Item, exemple cod bun vs. cod greșit, FAQ

---

## ❓ Probleme Frecvente

### "cmake is not recognized" sau "g++ is not recognized"

**Cauză**: Nu ai instalat compilatorul C++ sau CMake.

**Soluție**: Citește **[INSTALARE.md](INSTALARE.md)**

**Soluție rapidă pentru Windows**:
1. Instalează WSL: `wsl --install` în PowerShell (Administrator)
2. După repornire: `sudo apt install g++`
3. Rulează: `./build_manual.sh`

### Programul nu compilează

Verifică că ai toate fișierele în `src/`:
- `DatabaseConnection.h` și `.cpp`
- `SecureDatabaseConnection.h` și `.cpp`
- `main_database.cpp`

### Vreau să văd exemplul original (Resource/AdvancedResource)

Exemplul original nu mai este inclus implicit. Proiectul se concentrează pe exemplul palpabil (Database Connection) care demonstrează aceleași concepte într-un mod mai intuitiv.

---

## 🎯 De ce acest exemplu este "palpabil"?

| Aspect | Abstract | Palpabil |
|--------|----------|----------|
| **Context** | `Resource r("name")` | `DatabaseConnection db("localhost", 5432, "mydb")` |
| **Înțelegere** | Ce e un "Resource"? | Toată lumea știe ce e o conexiune DB! |
| **Funcții** | `display()` | `connect()`, `disconnect()`, `authenticate()` |
| **Real-world** | Generic | Cod pe care l-ai putea scrie în producție |

---

## 🎉 Rezumat Items

✅ **Item 10**: `return *this;` pentru înlănțuire (`a = b = c`)  
✅ **Item 11**: Verifică `if (this == &rhs)` pentru self-assignment  
✅ **Item 12**: Invocă `BaseClass::operator=(rhs)` și `BaseClass(other)` în clase derivate

---

## 👨‍💻 Autor

Tema 2 - PAOO (Programare Avansată Orientată pe Obiecte)  
Exemplu demonstrativ pentru Items 10, 11, 12 din **Effective C++** de Scott Meyers

**Baftă la laborator!** 🚀
