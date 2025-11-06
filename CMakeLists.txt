# Versiunea minimă de CMake
cmake_minimum_required(VERSION 3.10)

# Numele proiectului și limbajul
project(UserProfileDemo CXX)

# Setăm standardul C++ (e.g., C++17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Găsim sursele
file(GLOB SOURCES "src/*.cpp")

# Creăm executabilul
add_executable(user_demo ${SOURCES})