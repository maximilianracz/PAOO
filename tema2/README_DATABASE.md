# Tema 2: Exemplu Palpabil - Sistem de Conexiuni la Baze de Date

## 🎯 De ce acest exemplu?

În loc de clase abstracte gen `Resource` și `AdvancedResource`, acest exemplu demonstrează aceleași concepte din **Effective C++ Items 10, 11, 12** folosind un **caz real de utilizare**: gestionarea conexiunilor la baze de date.

## 🏗️ Structura Claselor

### `DatabaseConnection` (Clasa de Bază)
Reprezintă o conexiune simplă la o bază de date PostgreSQL:
- **Membrii alocați dinamic**: `host`, `dbName`
- **Membrii simpli**: `port`, `connected`, `connectionTime`, `connectionId`
- **Funcționalități**: connect(), disconnect(), display()

### `SecureDatabaseConnection` (Clasa Derivată)
Extinde `DatabaseConnection` cu funcționalități de securitate:
- **Membrii alocați dinamic**: `username`, `password`
- **Membrii simpli**: `encryption`, `authenticated`, `securityLevel`
- **Funcționalități**: autentificare, encriptare (SSL/TLS)

## 📚 Ce demonstrează fiecare Item?

### Item 10: Have assignment operators return a reference to *this

**De ce este important?**
Permite înlănțuirea asignărilor, exact ca în tipurile built-in:

```cpp
DatabaseConnection db1, db2, db3;
db1 = db2 = db3;  // ✅ Funcționează datorită Item 10!
```

**Fără Item 10** (returnând `void`):
```cpp
void operator=(const DatabaseConnection& rhs);  // ❌ Greșit!
db1 = db2 = db3;  // ❌ Eroare de compilare!
```

**Exemplu din cod:**
```cpp
DatabaseConnection& DatabaseConnection::operator=(const DatabaseConnection& rhs) {
    // ... logică de copiere ...
    return *this;  // ✅ Returnează referință pentru înlănțuire
}
```

### Item 11: Handle assignment to self in operator=

**De ce este important?**
Fără verificare de self-assignment, `obj = obj` poate corupe datele:

```cpp
DatabaseConnection db("localhost", 5432, "mydb");
db = db;  // ⚠️ Fără Item 11, ar putea cauza crash!
```

**Problema fără Item 11:**
```cpp
DatabaseConnection& operator=(const DatabaseConnection& rhs) {
    delete[] host;              // ❌ Ștergem datele
    host = new char[...];       // ❌ Încercăm să copiem din memorie ștearsă!
    strcpy(host, rhs.host);     // ❌ CRASH sau date corupte!
    return *this;
}
```

**Soluția cu Item 11:**
```cpp
DatabaseConnection& operator=(const DatabaseConnection& rhs) {
    if (this == &rhs) {         // ✅ Verificare self-assignment
        return *this;
    }
    
    // Abordare exception-safe:
    char* tempHost = duplicateString(rhs.host);  // Alocăm înainte
    delete[] host;                                // Șterge sigur
    host = tempHost;                              // Asignează
    
    return *this;
}
```

### Item 12: Copy all parts of an object

**De ce este important?**
Clasele derivate TREBUIE să invoce funcțiile de copiere ale clasei de bază, altfel unele date rămân necopiate!

**Problema fără Item 12:**
```cpp
// ❌ GREȘIT - nu invocă copy constructor-ul bazei!
SecureDatabaseConnection::SecureDatabaseConnection(const SecureDatabaseConnection& other)
    : username(nullptr), password(nullptr) {  // Lipsește `: DatabaseConnection(other)`
    
    // Copiem doar membrii din SecureDatabaseConnection
    username = duplicateString(other.username);
    password = duplicateString(other.password);
    
    // ❌ PROBLEMĂ: host, port, dbName NU sunt copiate!
    // ❌ Obiectul va avea date inconsistente!
}
```

**Soluția corectă cu Item 12:**
```cpp
// ✅ CORECT - invocă copy constructor-ul bazei
SecureDatabaseConnection::SecureDatabaseConnection(const SecureDatabaseConnection& other)
    : DatabaseConnection(other),  // ✅ CRITIC! Copiază părțile din bază
      username(nullptr), password(nullptr), encryption(other.encryption) {
    
    // Acum copiem și membrii din clasa derivată
    username = duplicateString(other.username);
    password = duplicateString(other.password);
    
    // ✅ Toate datele sunt copiate corect!
}
```

**La fel pentru operator=:**
```cpp
SecureDatabaseConnection& operator=(const SecureDatabaseConnection& rhs) {
    if (this == &rhs) return *this;  // Item 11
    
    DatabaseConnection::operator=(rhs);  // ✅ Item 12: Copiem părțile din bază
    
    // Apoi copiem părțile din clasa derivată
    char* tempUsername = duplicateString(rhs.username);
    char* tempPassword = duplicateString(rhs.password);
    
    delete[] username;
    delete[] password;
    
    username = tempUsername;
    password = tempPassword;
    
    return *this;  // Item 10
}
```

## 🚀 Rulare Rapidă

### Opțiunea 1: Script Automat (Recomandat)

**Linux/Mac/Git Bash:**
```bash
chmod +x build_and_run.sh
./build_and_run.sh
```

**Windows (CMD/PowerShell):**
```cmd
build_and_run.bat
```

**Opțiuni disponibile:**
```bash
./build_and_run.sh --help           # Afișează opțiunile
./build_and_run.sh                  # Rulează exemplul database (default)
./build_and_run.sh --original       # Rulează exemplul original
./build_and_run.sh --all            # Rulează ambele exemple
./build_and_run.sh --clean          # Clean build + run
./build_and_run.sh -c -a            # Clean + run all
```

### Opțiunea 2: Manual cu CMake

```bash
# Configurare + Compilare + Rulare (tot într-o comandă)
cmake -S . -B build && cmake --build build --target run

# Sau separat:
cmake -S . -B build                    # Configurare
cmake --build build                    # Compilare
cmake --build build --target run       # Rulare exemplu database

# Alte opțiuni:
cmake --build build --target run_original   # Rulează exemplul original
cmake --build build --target run_all        # Rulează ambele exemple
```

### Opțiunea 3: Compilare manuală (fără CMake)

```bash
# Linux/WSL/Mac
g++ -std=c++11 -Isrc -o tema2_db \
    src/main_database.cpp \
    src/DatabaseConnection.cpp \
    src/SecureDatabaseConnection.cpp
./tema2_db

# Windows
g++ -std=c++11 -Isrc -o tema2_db.exe ^
    src/main_database.cpp ^
    src/DatabaseConnection.cpp ^
    src/SecureDatabaseConnection.cpp
tema2_db.exe
```

## 📊 Output-ul Programului

Programul demonstrează toate cele 3 Items prin teste interactive:

1. **Item 10 Test**: Înlănțuirea asignărilor
   - Creează 3 conexiuni diferite
   - Execută `db1 = db2 = db3`
   - Verifică că toate au aceleași valori

2. **Item 11 Test**: Self-assignment safety
   - Creează o conexiune securizată
   - Execută `secureDb = secureDb`
   - Verifică că datele rămân intacte

3. **Item 12 Test**: Copierea completă în clase derivate
   - Demonstrează copy constructor
   - Demonstrează copy assignment operator
   - Arată că TOATE datele (bază + derivată) sunt copiate

4. **Scenariu Real**: Migrare bază de date
   - Simulare practică: clonarea unei conexiuni de producție
   - Demonstrează cum toate conceptele lucrează împreună

## 🎓 Învățăminte Cheie

### Item 10: Return reference to *this
- ✅ Permite înlănțuirea: `a = b = c`
- ✅ Consistență cu tipurile built-in
- ❌ Nu returna `void` sau o copie!

### Item 11: Handle self-assignment
- ✅ Verifică `if (this == &rhs)` sau folosește copy-and-swap
- ✅ Abordare exception-safe: alocă înainte de a șterge
- ❌ Nu șterge resursele fără protecție!

### Item 12: Copy all parts
- ✅ În copy constructor: invocă `: BaseClass(other)`
- ✅ În operator=: invocă `BaseClass::operator=(rhs)`
- ❌ Nu uita niciodată să copiezi părțile din bază!

## 🔗 Comparație cu Exemplul Original

| Aspect | Original | Database (Palpabil) |
|--------|----------|---------------------|
| Clasa de bază | `Resource` | `DatabaseConnection` |
| Clasa derivată | `AdvancedResource` | `SecureDatabaseConnection` |
| Context | Abstract, generic | Real-world, concret |
| Membri dinamici | `name`, `data[]` | `host`, `dbName`, `username`, `password` |
| Funcționalități | Display, logging | Connect, disconnect, authenticate |
| Intuitivitate | Medie | Mare (toată lumea știe ce e o conexiune DB) |

## 📝 Fișiere

```
tema2/
├── src/
│   ├── DatabaseConnection.h           # Clasa de bază (header)
│   ├── DatabaseConnection.cpp         # Implementare clasa de bază
│   ├── SecureDatabaseConnection.h     # Clasa derivată (header)
│   ├── SecureDatabaseConnection.cpp   # Implementare clasa derivată
│   ├── main_database.cpp              # Program principal cu teste
│   ├── Resource.h                     # Exemplul original (păstrat)
│   ├── Resource.cpp
│   ├── AdvancedResource.h
│   ├── AdvancedResource.cpp
│   └── main.cpp                       # Main-ul original
├── build/                             # Directory de build (generat)
├── CMakeLists.txt                     # Configurare CMake
├── build_and_run.sh                   # Script Linux/Mac/Git Bash
├── build_and_run.bat                  # Script Windows
├── README.md                          # README original
└── README_DATABASE.md                 # Acest fișier

```

## 🆚 Când să folosești fiecare exemplu?

### Exemplul Original (`Resource`)
- Pentru înțelegerea conceptelor pure
- Pentru comparație cu cartea Effective C++
- Mai simplu, mai puțini membri

### Exemplul Database (Palpabil)
- Pentru înțelegerea aplicării practice
- Pentru prezentări și demonstrații
- Mai intuitiv, mai aproape de cod real
- Demonstrează importanța în scenarii reale

## 💡 Întrebări Frecvente

**Q: De ce sunt ambele exemple în același proiect?**
A: Pentru a compara conceptele abstracte cu aplicarea practică. Poți rula pe oricare sau pe ambele.

**Q: Care exemplu ar trebui să-l prezint la laborator?**
A: Exemplul Database este mai impresionant și mai ușor de explicat, dar ambele sunt corecte.

**Q: Pot șterge exemplul original?**
A: Da, dar e util să le ai pe ambele pentru comparație și învățare.

**Q: De ce trebuie să invoc funcțiile de bază în clasa derivată?**
A: Pentru că compilatorul NU o face automat în operator=! Dacă uiți, membrii din clasa de bază rămân necopiați, ceea ce duce la bug-uri greu de depistat.

## 🎯 Concluzie

Acest exemplu demonstrează că **Items 10, 11, 12 din Effective C++** nu sunt doar reguli abstracte, ci practici esențiale pentru cod sigur și corect în aplicații reale!

🚀 **Succes la laborator!**



