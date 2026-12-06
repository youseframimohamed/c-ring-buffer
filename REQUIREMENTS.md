# C-Ring-Buffer — Requirements

## 1. Project Overview

C-Ring-Buffer is a lightweight circular buffer library written in C for embedded systems.

The library provides a fixed-size buffer for storing and retrieving bytes efficiently using head and tail indices.

## 2. Functional Requirements

- The buffer must have a fixed capacity.
- The buffer must store unsigned 8-bit data.
- The library must support inserting a byte.
- The library must support retrieving a byte.
- The library must detect empty and full states.
- The library must report the number of stored elements.
- The buffer must support circular indexing (wrap-around).

## 3. Buffer Behaviour

- Inserting data into a full buffer must be rejected.
- Retrieving data from an empty buffer must be rejected.
- Reading and writing must preserve FIFO (First In, First Out) order.
- The implementation must not dynamically allocate memory.

## 4. Error Handling

The library must handle:

- NULL pointers.
- Zero-capacity buffers.
- Full buffer conditions.
- Empty buffer conditions.
- Invalid arguments.

## 5. Technical Constraints

- Programming Language: C
- C Standard: C99
- Data Type: uint8_t
- Memory Allocation: Static / caller-provided storage
- Build System: Makefile
- Testing: Automated C tests

## 6. Testing Requirements

Tests must cover:

- Initialisation.
- Basic insertion and retrieval.
- Empty buffer.
- Full buffer.
- FIFO behaviour.
- Wrap-around.
- Repeated read and write operations.
- Invalid arguments.