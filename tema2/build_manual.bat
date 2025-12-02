@echo off
REM Compilare manuala fara CMake - Windows
REM Tema 2 - Effective C++ Items 10, 11, 12

echo.
echo ╔════════════════════════════════════════════════════════════════╗
echo ║  Compilare Manuala - Tema 2 (fara CMake)                      ║
echo ╚════════════════════════════════════════════════════════════════╝
echo.

echo Verificare compilator g++...
where g++ >nul 2>&1
if errorlevel 1 (
    echo.
    echo ✗ Eroare: g++ nu este instalat sau nu este in PATH!
    echo.
    echo Pentru a instala g++ pe Windows:
    echo   1. Instaleaza MinGW: https://www.mingw-w64.org/
    echo   2. Sau instaleaza MSYS2: https://www.msys2.org/
    echo   3. Sau foloseste WSL (Windows Subsystem for Linux)
    echo.
    pause
    exit /b 1
)

echo ✓ g++ gasit!
echo.

echo Compilare proiect...
echo ═══════════════════════════════════════════════════════════════
echo.

g++ -std=c++11 -Isrc -o tema2.exe ^
    src/main_database.cpp ^
    src/DatabaseConnection.cpp ^
    src/SecureDatabaseConnection.cpp

if errorlevel 1 (
    echo.
    echo ✗ Eroare la compilare!
    pause
    exit /b 1
)

echo.
echo ✓ Compilare reusita!
echo.

echo Rulare program...
echo ═══════════════════════════════════════════════════════════════
echo.

tema2.exe

echo.
echo ╔════════════════════════════════════════════════════════════════╗
echo ║                  🎉 Finalizat!                                 ║
echo ╚════════════════════════════════════════════════════════════════╝
echo.

pause



