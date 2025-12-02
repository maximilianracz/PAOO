cmake_minimum_required(VERSION 3.10)

project(Tema2_Items_10_11_12 VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Exemplul palpabil (DatabaseConnection/SecureDatabaseConnection)
add_executable(tema2
    src/main_database.cpp
    src/DatabaseConnection.cpp
    src/SecureDatabaseConnection.cpp
)

target_include_directories(tema2 PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Optional: Enable warnings
if(MSVC)
    target_compile_options(tema2 PRIVATE /W4)
else()
    target_compile_options(tema2 PRIVATE -Wall -Wextra -pedantic)
endif()

# Set output directory
set_target_properties(tema2 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Add custom target to build and run
add_custom_target(run
    COMMAND tema2
    DEPENDS tema2
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    COMMENT "Running Tema 2 - Database Connection Example..."
)

message(STATUS "")
message(STATUS "╔════════════════════════════════════════════════════════════════╗")
message(STATUS "║  Tema 2 - Effective C++ Items 10, 11, 12                      ║")
message(STATUS "║  Exemplu Palpabil: Sistem de Conexiuni la Baze de Date        ║")
message(STATUS "╚════════════════════════════════════════════════════════════════╝")
message(STATUS "")
message(STATUS "📁 Source directory: ${CMAKE_SOURCE_DIR}/src")
message(STATUS "🔨 Build directory: ${CMAKE_BINARY_DIR}")
message(STATUS "")
message(STATUS "⚡ Quick commands:")
message(STATUS "   cmake -S . -B build && cmake --build build --target run")
message(STATUS "   ./build_and_run.sh  (sau bash build_and_run.sh)")
message(STATUS "")
