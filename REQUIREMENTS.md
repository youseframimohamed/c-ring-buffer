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

### Full Buffer Policy

The library must follow a Reject Policy.

When the buffer is full:

- `rb_put()` must return `false`.
- The new byte must not be inserted.
- Existing stored data must remain unchanged.
- The oldest unread byte must never be overwritten.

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
- Rejection of new data when the buffer is full.
- Preservation of existing data after a rejected write.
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

## 8. Interrupt Safety Considerations

The library does not provide built-in thread or interrupt synchronisation.

Concurrent access from an interrupt service routine and the main application requires appropriate platform-specific protection.

The shared `count` variable must be protected against concurrent modification.

The `volatile` keyword alone does not guarantee safe concurrent access.

## 9. UART Application

The library should support use in UART receive applications.

A UART receive interrupt can insert incoming bytes into the ring buffer, while the main application retrieves and processes them.

The buffer must be initialised before enabling the UART receive interrupt.