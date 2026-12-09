# C-Ring-Buffer — Software Design

## 1. Design Overview

C-Ring-Buffer uses a fixed-size circular buffer to store and retrieve bytes efficiently.

The implementation uses head and tail indices to manage read and write operations without moving existing data.

The library follows a simple FIFO (First In, First Out) approach and is designed for embedded systems and resource-constrained environments.

## 2. Data Structure

The `RingBuffer` structure contains:

- **buffer:** Pointer to the caller-provided storage area.
- **capacity:** Maximum number of bytes the buffer can store.
- **head:** Index of the next write position.
- **tail:** Index of the next read position.
- **count:** Number of currently stored bytes.

### Initialisation

A `RingBuffer` should be zero-initialised before `rb_init()` is called, ensuring that its fields start in a known state.

```c
RingBuffer rb = {0};
uint8_t storage[8];

rb_init(&rb, storage, sizeof(storage));
```

The buffer must be successfully initialised before any other ring buffer operation is performed.

## 3. Buffer Management

The buffer follows FIFO (First In, First Out) behaviour.

- New bytes are inserted at the head position.
- Existing bytes are retrieved from the tail position.
- Both indices wrap around when reaching the buffer capacity.
- The count field distinguishes between empty and full states.
- The implementation uses modulo arithmetic to manage circular indexing.

Because the implementation uses a separate `count` variable to distinguish between full and empty states, all available storage positions can be used. No slot is sacrificed to distinguish these states.

## 4. Ring Buffer Visualisation

The following diagram illustrates the circular indexing mechanism:

```text
 Index:    0    1    2    3    4    5    6    7
         +----+----+----+----+----+----+----+----+
 Buffer: |    |    | D  | E  | F  |    |    |    |
         +----+----+----+----+----+----+----+----+
                    ^              ^
                   tail           head

                Next read      Next write
```

Both indices wrap around to the beginning when they reach the buffer capacity.

The implementation uses modulo arithmetic:

`index = (index + 1) % capacity`

## 5. Full Buffer Policy

The library uses a Reject Policy.

When the buffer is full, new data is rejected rather than overwriting existing data.

This prevents unread data from being silently lost.

## 6. Memory Management

The library does not allocate memory dynamically.

The caller provides the storage area and its capacity during initialisation.

The provided storage must remain valid throughout the lifetime of the RingBuffer instance.

This approach provides predictable memory usage, which is important in embedded systems.

## 7. Interrupt Safety

The library does not provide built-in thread or interrupt synchronisation.

Although a Single-Producer, Single-Consumer (SPSC) model may be used in an embedded application, the current implementation requires additional protection when accessed concurrently.

For example:

- The UART receive interrupt acts as the producer and calls `rb_put()`.
- The main application acts as the consumer and calls `rb_get()`.
- Both operations modify the shared `count` variable.
- Concurrent access to `count` can cause lost updates or inconsistent buffer state.

### Critical Section Requirements

When using the current implementation between an ISR and the main application:

- The main application must protect operations that access shared buffer state against interruption.
- A critical section can temporarily disable the relevant interrupt while the main application performs a buffer operation.
- The critical section must be implemented using platform-specific mechanisms.
- Critical-section functions must provide the appropriate compiler memory barriers and CPU ordering guarantees.
- All other concurrent access to the same buffer must also be appropriately protected.

A single UART receive ISR may call `rb_put()` without its own critical section only when no other interrupt accessing the same buffer can pre-empt it, and the main application protects its own access appropriately.

The `volatile` keyword alone does not guarantee atomicity, mutual exclusion, or safe concurrent access.

The current implementation must not be considered inherently thread-safe or ISR-safe.

Additional synchronisation is required when using multiple producers, multiple consumers, or multiple execution contexts.

## 8. UART Application

A UART receive interrupt can place incoming bytes into the ring buffer.

The main application can retrieve and process these bytes independently.

This separates data reception from data processing and can help simplify embedded communication workflows.

The ring buffer must be initialised before enabling the UART receive interrupt.

When using the current implementation, shared buffer access must follow the critical-section requirements described above.

## 9. Error Handling

Operations return boolean status values to indicate success or failure.

The implementation handles:

- NULL pointers.
- Zero-capacity initialisation.
- Attempts to write to a full buffer.
- Attempts to read from an empty buffer.
- Invalid operation arguments.
- Corrupted internal state, including out-of-range indices and a count greater than the buffer capacity.

The `rb_count()` function returns zero when given an invalid pointer or a buffer with an inconsistent internal state.

The `rb_is_empty()` and `rb_is_full()` functions return `false` when given an invalid buffer. Therefore, a `false` result alone does not confirm that the buffer is valid.