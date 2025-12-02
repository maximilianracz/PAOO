cmake_minimum_required(VERSION 3.10)
project(PAOO_Tema3_RAII)

# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Add compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Create output directory for executables
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Source files
set(SOURCES
    src/main.cpp
    src/Investment.cpp
    src/Mutex.cpp
    src/item13_demo.cpp
    src/item14_demo.cpp
)

# Create executable
add_executable(tema3 ${SOURCES})

# Print configuration information
message(STATUS "═════════════════════════════════════════")
message(STATUS "  PAOO Tema 3: RAII and Resource Management")
message(STATUS "═════════════════════════════════════════")
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "Output Directory: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "═════════════════════════════════════════")

