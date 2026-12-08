# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -Werror -std=c99

# Include directories
INCLUDES = -Iinclude

# Source files
SRC = src/ring_buffer.c
TEST_SRC = tests/test_ring_buffer.c

# Executable
TARGET = test_ring_buffer.exe

# Default target
all: $(TARGET)

# Build test executable
$(TARGET): $(SRC) $(TEST_SRC) include/ring_buffer.h
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) $(TEST_SRC) -o $(TARGET)

# Run tests
test: $(TARGET)
	cmd /C $(TARGET)

# Remove generated files
clean:
	cmd /C del /Q $(TARGET) 2>NUL

.PHONY: all test clean