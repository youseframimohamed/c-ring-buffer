# C-Ring-Buffer — Requirements

## 1. Project Overview

C-Ring-Buffer is a lightweight circular buffer library written in C for embedded systems and resource-constrained environments.

The library provides a fixed-size buffer for storing and retrieving unsigned 8-bit values efficiently using head and tail indices.

## 2. Functional Requirements

The library must:

- Provide a buffer with a fixed capacity.
- Store unsigned 8-bit data using `uint8_t`.
- Support inserting a single byte.
- Support retrieving a single byte.
- Detect empty and full buffer states.
- Report the number of currently stored elements.
- Support circular indexing (wrap-around).
- Preserve FIFO (First In, First Out) behaviour.

## 3. Buffer Behaviour

- Inserting data into a full buffer must be rejected.
- Retrieving data from an empty buffer must be rejected.
- Existing unread data must never be overwritten.
- Reading and writing must preserve FIFO order.
- The buffer must use caller-provided storage.
- The implementation must not dynamically allocate memory.

## 4. Error Handling

The library must handle:

- NULL pointers.
- Zero-capacity initialisation.
- Full buffer conditions.
- Empty buffer conditions.
- Invalid function arguments.

Operations must return appropriate status values to indicate success or failure.

## 5. Technical Constraints

| Requirement | Specification |
|---|---|
| Programming Language | C |
| C Standard | C99 |
| Data Type | `uint8_t` |
| Memory Allocation | Caller-provided storage |
| Build System | GNU Make / MinGW Make |
| Compiler | GCC |
| Testing | Automated C tests |

## 6. Testing Requirements

Automated tests must cover:

- Buffer initialisation.
- Invalid initialisation arguments.
- Basic insertion and retrieval.
- Empty buffer conditions.
- Full buffer conditions.
- FIFO behaviour.
- Wrap-around behaviour.
- Repeated read and write operations.
- Single-byte buffer capacity.
- NULL pointer handling.
- Buffer occupancy tracking.

## 7. Build and Execution

The project must provide a Makefile supporting:

- Building the test executable.
- Running automated tests.
- Cleaning generated build files.

The build process must use compiler warnings and the C99 standard.