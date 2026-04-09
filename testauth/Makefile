# ============================================================
# Makefile - OS Authentication System Build Configuration
# ============================================================
# 
# Usage:
#   make          → Build the project
#   make clean    → Remove build artifacts
#   make run      → Build and run
#
# Requirements:
#   - g++ or clang++ with C++17 support
#   - On Mac: xcode-select --install
#   - On Linux: sudo apt install g++ make
# ============================================================

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I include
LDFLAGS = -pthread

# Source files
SRCS = src/main.cpp \
       src/logger.cpp \
       src/filemanager.cpp \
       src/memory.cpp \
       src/scheduler.cpp \
       src/sync.cpp \
       src/auth.cpp

# Output binary
TARGET = authsystem

# Default target: build
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $(TARGET) $(SRCS)

# Build and run
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts and data files
clean:
	rm -f $(TARGET)
	rm -f data/users.dat data/audit.log

.PHONY: all run clean
