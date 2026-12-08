CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99
INCLUDES = -Iinclude

SRC = src/ring_buffer.c
TEST_SRC = tests/test_ring_buffer.c
HEADERS = include/ring_buffer.h

ifeq ($(OS),Windows_NT)
    TARGET = test_ring_buffer.exe
    RUN = cmd /C $(TARGET)
    CLEAN = cmd /C del /Q $(TARGET) 2>NUL
else
    TARGET = test_ring_buffer
    RUN = ./$(TARGET)
    CLEAN = rm -f $(TARGET) test_ring_buffer_sanitized
endif

all: $(TARGET)

$(TARGET): $(SRC) $(TEST_SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(INCLUDES) $(SRC) $(TEST_SRC) -o $(TARGET)

test: $(TARGET)
	$(RUN)

# Linux / WSL only
sanitize:
	$(CC) $(CFLAGS) -g -O1 -fsanitize=address,undefined \
	    -fno-omit-frame-pointer $(INCLUDES) $(SRC) $(TEST_SRC) \
	    -o test_ring_buffer_sanitized
	./test_ring_buffer_sanitized

clean:
	$(CLEAN)

.PHONY: all test sanitize clean