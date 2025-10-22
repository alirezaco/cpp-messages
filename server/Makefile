# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Iinclude -MMD -MP
LDFLAGS = -luuid

# Directories
SRC_DIR = lib
MAIN_SRC = src
MESSAGE_SRC = src/message
INCLUDE_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.cpp)
MAIN_FILES = $(wildcard $(MAIN_SRC)/*.cpp)
MESSAGE_FILES = $(wildcard $(MESSAGE_SRC)/*.cpp)

# Object files
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRC_FILES))
MAIN_OBJS = $(patsubst $(MAIN_SRC)/%.cpp, $(BUILD_DIR)/%.o, $(MAIN_FILES))
MESSAGE_OBJS = $(patsubst $(MESSAGE_SRC)/%.cpp, $(BUILD_DIR)/%.o, $(MESSAGE_FILES))

# Output binary
name ?= main
TARGET = $(BIN_DIR)/$(name)

# Dependency files
DEPS = $(OBJS:.o=.d) $(MAIN_OBJS:.o=.d) $(MESSAGE_OBJS:.o=.d)

# Default target
all: $(TARGET)

# Build the main binary
$(TARGET): $(OBJS) $(MAIN_OBJS) $(MESSAGE_OBJS) | $(BIN_DIR)
		$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

# Compile source files into object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
		$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile main.cpp
$(BUILD_DIR)/%.o: $(MAIN_SRC)/%.cpp | $(BUILD_DIR)
		$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile message/*.cpp
$(BUILD_DIR)/%.o: $(MESSAGE_SRC)/%.cpp | $(BUILD_DIR)
		$(CXX) $(CXXFLAGS) -c $< -o $@

# Create build and bin directories if they don't exist
$(BUILD_DIR):
		mkdir -p $(BUILD_DIR)

$(BIN_DIR):
		mkdir -p $(BIN_DIR)

# Clean build files
clean:
		rm -rf $(BUILD_DIR) $(BIN_DIR)

# Phony targets
.PHONY: all clean

# Include dependencies
-include $(DEPS)