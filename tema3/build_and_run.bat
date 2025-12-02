@echo off
setlocal enabledelayedexpansion

echo.
echo ================================================================
echo.
echo          PAOO Tema 3: RAII and Resource Management
echo.
echo  Item 13: Use objects to manage resources
echo  Item 14: Think carefully about copying behavior
echo.
echo ================================================================
echo.

REM Create build directory
echo [1/4] Creating build directory...
if not exist "build" (
    mkdir build
    echo [SUCCESS] Build directory created
) else (
    echo [SUCCESS] Build directory already exists
)
echo.

REM Navigate to build directory
cd build

REM Configure with CMake
echo [2/4] Configuring with CMake...
cmake .. -DCMAKE_BUILD_TYPE=Release
if %errorlevel% neq 0 (
    echo [ERROR] CMake configuration failed!
    pause
    exit /b 1
)
echo [SUCCESS] CMake configuration successful
echo.

REM Build the project
echo [3/4] Building the project...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo [ERROR] Build failed!
    pause
    exit /b 1
)
echo [SUCCESS] Build successful
echo.

REM Run the executable
echo [4/4] Running the executable...
echo ================================================================
echo.

if exist "bin\Release\tema3.exe" (
    bin\Release\tema3.exe
) else if exist "bin\tema3.exe" (
    bin\tema3.exe
) else if exist "Release\tema3.exe" (
    Release\tema3.exe
) else if exist "tema3.exe" (
    tema3.exe
) else (
    echo [ERROR] Executable not found!
    pause
    exit /b 1
)

echo.
echo ================================================================
echo [SUCCESS] Execution completed
echo.
pause

