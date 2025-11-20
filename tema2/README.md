# Tema 2: Effective C++ Items 10, 11, 12

## Rulare cu o singură comandă

### Windows (PowerShell/CMD):
```bash
cd "tema 2"
cmake -S . -B build && cmake --build build --target run
```

### Linux/WSL/Mac:
```bash
cd "tema 2"
cmake -S . -B build && cmake --build build --target run
```

## Structura Proiectului

```
tema 2/
├── src/                    # Cod sursă
│   ├── Resource.h          # Clasa de bază (Items 10, 11)
│   ├── Resource.cpp        
│   ├── AdvancedResource.h  # Clasa derivată (Item 12)
│   ├── AdvancedResource.cpp
│   └── main.cpp            # Program principal cu teste
├── build/                  # Director de compilare (generat)
│   └── bin/
│       └── tema2           # Executabil
└── CMakeLists.txt          # Configurare CMake
```

## Ce demonstrează acest proiect?

### Item 10: Have assignment operators return a reference to *this
- Permite înlănțuirea: `a = b = c`
- Returnează `ClassName&` nu `void`

### Item 11: Handle assignment to self in operator=
- Previne coruperea în cazul `obj = obj`
- Tehnici: identity test + exception-safe ordering

### Item 12: Copy all parts of an object
- Copy constructor și copy assignment trebuie să copieze ALL părțile
- Clasele derivate TREBUIE să invoce funcțiile de bază
- Vezi `AdvancedResource` pentru exemplu corect

## Compilare manuală (fără CMake)

```bash
# Linux/WSL
g++ -std=c++11 -Isrc -o tema2 src/main.cpp src/Resource.cpp src/AdvancedResource.cpp
./tema2

# Windows
g++ -std=c++11 -Isrc -o tema2.exe src/main.cpp src/Resource.cpp src/AdvancedResource.cpp
tema2.exe
```
