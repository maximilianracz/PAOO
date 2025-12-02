@echo off
REM Script pentru build si run automat cu CMake (Windows)
REM Tema 2 - Effective C++ Items 10, 11, 12

setlocal enabledelayedexpansion

REM Banner
echo.
echo ╔════════════════════════════════════════════════════════════════╗
echo ║                                                                ║
echo ║     🚀 Build ^& Run Script - Tema 2 PAOO                       ║
echo ║     📚 Effective C++ Items 10, 11, 12                         ║
echo ║                                                                ║
echo ╚════════════════════════════════════════════════════════════════╝
echo.

REM Parse argumente
set CLEAN=0

:parse_args
if "%~1"=="" goto end_parse_args
if /i "%~1"=="--clean" set CLEAN=1
if /i "%~1"=="-c" set CLEAN=1
if /i "%~1"=="--help" goto show_help
if /i "%~1"=="-h" goto show_help
shift
goto parse_args

:show_help
echo Utilizare: %0 [optiuni]
echo.
echo Optiuni:
echo   --clean, -c        Curata build-ul anterior inainte de rebuild
echo   --help, -h         Afiseaza acest mesaj
echo.
echo Exemple:
echo   %0                 # Ruleaza programul
echo   %0 --clean         # Clean build + rulare
goto :eof

:end_parse_args

REM Clean daca e necesar
if %CLEAN%==1 (
    echo 🧹 Curatare build anterior...
    if exist build (
        rmdir /s /q build
        echo    ✓ Build anterior sters
    ) else (
        echo    ℹ Nu exista build anterior
    )
    echo.
)

REM Step 1: Configurare CMake
echo ═══════════════════════════════════════════════════════════════
echo Step 1/3: 🔧 Configurare CMake
echo ═══════════════════════════════════════════════════════════════
echo.

cmake -S . -B build
if errorlevel 1 (
    echo ✗ Eroare la configurarea CMake!
    exit /b 1
)
echo ✓ Configurare CMake reusita!
echo.

REM Step 2: Compilare
echo ═══════════════════════════════════════════════════════════════
echo Step 2/3: 🔨 Compilare proiect
echo ═══════════════════════════════════════════════════════════════
echo.

cmake --build build
if errorlevel 1 (
    echo ✗ Eroare la compilare!
    exit /b 1
)
echo ✓ Compilare reusita!
echo.

REM Step 3: Rulare
echo ═══════════════════════════════════════════════════════════════
echo Step 3/3: ▶️  Rulare program
echo ═══════════════════════════════════════════════════════════════
echo.

echo 🎯 Rulare Tema 2 - Database Connection Example
echo.
cmake --build build --target run
if errorlevel 1 (
    echo.
    echo ✗ Eroare la rularea programului!
    exit /b 1
)
echo.
echo ✓ Programul a rulat cu succes!

REM Footer
echo.
echo ╔════════════════════════════════════════════════════════════════╗
echo ║                  🎉 Toate operatiile finalizate!               ║
echo ╚════════════════════════════════════════════════════════════════╝
echo.

REM Informatii utile
echo 📝 Informatii utile:
echo    • Executabile: build\bin\
echo    • Fisiere obiect: build\CMakeFiles\
echo    • Pentru clean build: %0 --clean
echo    • Pentru help: %0 --help
echo.

endlocal

