# Quick Start Guide - PAOO Tema 3

## 🚀 Fastest Way to Run

### Windows Users with WSL (Recommended - like tema2)

If you built tema2 successfully with WSL, use the same approach:

```bash
# Open WSL terminal (Ubuntu, Debian, etc.)
cd /mnt/c/Users/maxim/Desktop/PAOO/PAOO/tema3
chmod +x build_and_run.sh
./build_and_run.sh
```

### Windows Users without WSL

#### Option 1: Install CMake for Windows
1. Download CMake from: https://cmake.org/download/
2. Install and add to PATH
3. Run: `build_and_run.bat`

#### Option 2: Use Git Bash
1. Make sure Git for Windows is installed (includes Git Bash)
2. Open Git Bash
3. Navigate to tema3 directory
4. Run:
```bash
chmod +x build_and_run.sh
./build_and_run.sh
```

### Linux / macOS Users

```bash
cd tema3
chmod +x build_and_run.sh
./build_and_run.sh
```

## 📋 What You'll See

The program will show an interactive menu:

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

**Choose option 3** to see all demonstrations!

## 🎯 What This Demonstrates

### Item 13: RAII (Resource Acquisition Is Initialization)
- ❌ Bad examples showing resource leaks
- ✅ Good examples using smart pointers
- Exception safety
- Automatic resource management

### Item 14: Copying Behavior in RAII Classes
- 🚫 **Prohibit Copying**: For unique resources (mutexes)
- 🔢 **Reference Counting**: For shared resources
- 📋 **Deep Copy**: For independent copies
- ➡️ **Transfer Ownership**: For movable resources

## 🔧 Troubleshooting

### "cmake: command not found"
- **Solution**: Use WSL (recommended) or install CMake for Windows

### "Permission denied" on .sh file
- **Solution**: Run `chmod +x build_and_run.sh`

### Build fails
- Make sure you have a C++14 compatible compiler
- Try cleaning: `rm -rf build` then rebuild

## 📚 Learning Path

1. **Start with Menu Option 1** - Learn RAII basics
2. **Then try Option 2** - Understand copying strategies
3. **Run Option 3** - See everything together
4. **Read the code** - Check `src/` directory for implementations

## 🎓 Key Concepts You'll Learn

✓ Why manual `delete` is dangerous  
✓ How smart pointers prevent leaks  
✓ When to use `unique_ptr` vs `shared_ptr`  
✓ Four strategies for copying RAII objects  
✓ Move semantics and ownership transfer  
✓ Exception-safe resource management  

## 💡 Pro Tips

- Watch the console output carefully - it shows resource lifecycle
- Try understanding why bad examples leak
- Compare bad vs good examples side-by-side
- Read the detailed comments in source files

---

**Need help?** Check `README.md` for detailed documentation.

