# ============================================================
# CMakeLists.txt - Alternative Build Configuration
# ============================================================
# 
# Usage:
#   mkdir build && cd build
#   cmake ..
#   make
#   ./authsystem
# ============================================================

cmake_minimum_required(VERSION 3.10)
project(AuthSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers
include_directories(include)

# Source files
set(SOURCES
    src/main.cpp
    src/logger.cpp
    src/filemanager.cpp
    src/memory.cpp
    src/scheduler.cpp
    src/sync.cpp
    src/auth.cpp
)

# Build executable
add_executable(authsystem ${SOURCES})

# Link pthread (required for std::thread on Linux/Mac)
find_package(Threads REQUIRED)
target_link_libraries(authsystem Threads::Threads)
