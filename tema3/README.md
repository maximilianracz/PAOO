# PAOO Tema 3: RAII and Resource Management

## Effective C++ Items 13 & 14

This project demonstrates two crucial resource management principles from "Effective C++" by Scott Meyers:

### Item 13: Use objects to manage resources (RAII)
- **RAII Principle**: Resource Acquisition Is Initialization
- Demonstrates resource leaks with raw pointers
- Shows proper resource management using smart pointers
- Examples with `std::unique_ptr` and `std::shared_ptr`
- Handles edge cases: early returns, exceptions, multiple ownership

### Item 14: Think carefully about copying behavior in resource-managing classes
Demonstrates four strategies for copying RAII objects:

1. **Prohibit Copying** - Delete copy operations (for mutexes, locks)
2. **Reference Counting** - Use `std::shared_ptr` with custom deleters
3. **Deep Copy** - Clone the underlying resource
4. **Transfer Ownership** - Use move semantics (like `std::unique_ptr`)

## Project Structure

```
tema3/
├── src/
│   ├── main.cpp              # Main menu and entry point
│   ├── Investment.h/cpp      # Investment hierarchy for Item 13
│   ├── item13_demo.cpp       # RAII demonstrations
│   ├── Mutex.h/cpp           # Mutex simulation for Item 14
│   └── item14_demo.cpp       # Copying behavior demonstrations
├── CMakeLists.txt            # CMake configuration
├── build_and_run.sh          # Linux/Mac/Git Bash build script
├── build_and_run.bat         # Windows build script
└── README.md                 # This file
```

## Requirements

- **C++ Compiler**: GCC 7+, Clang 5+, MSVC 2017+, or any compiler with C++14 support
- **CMake**: Version 3.10 or higher
- **Operating System**: Windows, Linux, or macOS

## Building and Running

### Windows

#### Option 1: Using the batch script (recommended)
```cmd
build_and_run.bat
```

#### Option 2: Manual build
```cmd
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
bin\Release\tema3.exe
```

### Linux / macOS / Git Bash on Windows

#### Option 1: Using the shell script (recommended)
```bash
chmod +x build_and_run.sh
./build_and_run.sh
```

#### Option 2: Manual build
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
./bin/tema3
```

## Examples Demonstrated

### Item 13 Examples:

1. **Bad Example 1**: Forgot to delete - resource leak
2. **Bad Example 2**: Early return - resource leak
3. **Bad Example 3**: Exception thrown - resource leak
4. **Good Example 1**: Using `std::unique_ptr` - automatic cleanup
5. **Good Example 2**: `unique_ptr` with early return - no leak
6. **Good Example 3**: `unique_ptr` with exception - no leak
7. **Good Example 4**: Using `std::shared_ptr` - reference counting
8. **Good Example 5**: Ownership transfer with move semantics

### Item 14 Examples:

1. **Strategy 1 - Prohibit Copying**: `LockNoCopy` class
   - Demonstrates deleted copy operations
   - Use case: Synchronization primitives

2. **Strategy 2 - Reference Counting**: `LockRefCount` class
   - Uses `shared_ptr` with custom deleter
   - Demonstrates shared ownership

3. **Strategy 3 - Deep Copy**: `FileHandle` class
   - Creates independent copies
   - Both copy constructor and assignment operator

4. **Strategy 4 - Transfer Ownership**: `Connection` class
   - Move-only semantics
   - Similar to `std::unique_ptr` behavior

## Interactive Menu

The program provides an interactive menu:
- **Option 1**: Run Item 13 demonstrations (RAII)
- **Option 2**: Run Item 14 demonstrations (Copying behavior)
- **Option 3**: Run all examples
- **Option 0**: Exit

## Key Takeaways

### RAII Benefits:
✓ Automatic resource cleanup  
✓ Exception-safe code  
✓ No manual memory management  
✓ Prevents resource leaks  
✓ Clear ownership semantics  

### Copying Strategies:
✓ Choose the right strategy for your resource  
✓ Make copying behavior explicit  
✓ Prevent accidental misuse  
✓ Document the chosen strategy  

## Educational Value

This project demonstrates:
- Modern C++ best practices
- Smart pointer usage
- RAII implementation
- Copy/move semantics
- Resource management patterns
- Exception safety

## Notes

- The project uses C++14 features (C++11 minimum required)
- All examples include detailed console output for clarity
- Resource creation/destruction is logged for educational purposes
- The code follows Effective C++ guidelines

## Author

Created for PAOO (Programarea Aplicațiilor Orientate pe Obiecte) course.

## License

Educational use only.

