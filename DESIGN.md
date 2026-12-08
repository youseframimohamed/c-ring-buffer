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

## 3. Buffer Management

The buffer follows FIFO (First In, First Out) behaviour.

- New bytes are inserted at the head position.
- Existing bytes are retrieved from the tail position.
- Both indices wrap around when reaching the buffer capacity.
- The count field distinguishes between empty and full states.
- The implementation uses modulo arithmetic to manage circular indexing.

## 4. Full Buffer Policy

The library uses a Reject Policy.

When the buffer is full, new data is rejected rather than overwriting existing data.

This prevents unread data from being silently lost.

## 5. Memory Management

The library does not allocate memory dynamically.

The caller provides the storage area and its capacity during initialisation.

This approach provides predictable memory usage, which is important in embedded systems.

## 6. Error Handling

Operations return boolean status values to indicate success or failure.

The implementation handles:

- NULL pointers.
- Zero-capacity initialisation.
- Attempts to write to a full buffer.
- Attempts to read from an empty buffer.
- Invalid operation arguments.

The `rb_count()` function returns zero when given an invalid buffer pointer or an uninitialised buffer.

## 7. Interrupt Safety Considerations

The library may be used in a single-producer, single-consumer (SPSC) application model.

For example, an interrupt service routine may produce incoming bytes while the main application consumes them.

However, the current implementation does not provide built-in thread or interrupt synchronisation.

The use of `volatile` alone does not guarantee atomicity or safe concurrent access.

Platform-specific synchronisation and appropriate memory-ordering mechanisms may therefore be required.

## 8. UART Application

A UART receive interrupt can place incoming bytes into the ring buffer.

The main application can retrieve and process these bytes independently.

This separates data reception from data processing and can help simplify embedded communication workflows.