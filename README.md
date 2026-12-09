# C-Ring-Buffer

A lightweight circular buffer library written in C, designed for embedded systems and resource-constrained environments.

**Author:** Yousef Rami  
**GitHub:** youseframimohamed

## Overview

C-Ring-Buffer provides a fixed-size FIFO (First In, First Out) data structure for storing and retrieving 8-bit unsigned values.

The library uses caller-provided storage and does not perform dynamic memory allocation, making it suitable for embedded applications where predictable memory usage is important.

## Features

- Fixed-capacity circular buffer.
- FIFO data handling.
- 8-bit unsigned data storage.
- Constant-time insertion and retrieval operations.
- Automatic wrap-around using circular indexing.
- Full and empty state detection.
- Buffer occupancy tracking.
- No dynamic memory allocation.
- Input validation and basic error handling.
- Reject policy when the buffer is full.

## How It Works

The ring buffer uses two indices to manage data:

- `head`: Points to the next write position.
- `tail`: Points to the next read position.

The following diagram illustrates a buffer containing three bytes:

```text
Index:    0    1    2    3    4    5    6    7
        +----+----+----+----+----+----+----+----+
Buffer: |    |    | D  | E  | F  |    |    |    |
        +----+----+----+----+----+----+----+----+
                   ^              ^
                  tail           head
               Next read      Next write

When an index reaches the end of the buffer,
it wraps around to index 0.

Index update:
index = (index + 1) % capacity
```

## Usage

### Initialisation

Declare the `RingBuffer` structure with zero initialisation before using it:

```c
RingBuffer rb = {0};
uint8_t storage[8];

rb_init(&rb, storage, sizeof(storage));
```

Zero initialisation ensures that the buffer pointer starts as `NULL` before `rb_init()` is called.

The buffer must be successfully initialised before any other ring buffer operation is performed.

## UART Receive Example

A ring buffer can be used in embedded systems to handle UART reception efficiently.

The UART receive interrupt acts as the producer, storing incoming bytes in the ring buffer. The main application acts as the consumer, retrieving and processing the received data.

### Example

```c
#include "ring_buffer.h"

#include <stdint.h>

#define RX_BUFFER_SIZE 64

static uint8_t rx_storage[RX_BUFFER_SIZE];
static RingBuffer rx_buffer;

/*
 * Initialise the receive buffer.
 * This must happen before enabling UART interrupts.
 */
void uart_rx_init(void)
{
    rb_init(
        &rx_buffer,
        rx_storage,
        RX_BUFFER_SIZE
    );
}

/*
 * UART receive interrupt handler.
 *
 * UART_DATA_REGISTER is hardware-specific.
 */
void UART_RX_IRQHandler(void)
{
    uint8_t received_byte = UART_DATA_REGISTER;

    /*
     * Insert the received byte.
     * The operation fails if the buffer is full.
     */
    (void)rb_put(&rx_buffer, received_byte);
}

/*
 * Main application loop.
 *
 * The critical section must prevent the UART interrupt
 * from accessing the ring buffer during rb_get().
 */
void uart_process_received_data(void)
{
    uint8_t received_byte;

    while (1)
    {
        platform_enter_critical();

        bool received = rb_get(
            &rx_buffer,
            &received_byte
        );

        platform_exit_critical();

        if (received)
        {
            process_byte(received_byte);
        }
    }
}
```

**Note:**

- `UART_DATA_REGISTER` is a hardware-specific register.
- `platform_enter_critical()` and `platform_exit_critical()` represent platform-specific interrupt protection functions.
- `process_byte()` represents application-specific data processing.
- The critical section protects access to the shared buffer state.
- The receive buffer must be initialised before enabling UART interrupts.
- The ISR may call `rb_put()` without its own critical section only if no other interrupt using the same buffer can pre-empt it. The main application must still protect its access appropriately.

This example illustrates the application flow. The critical-section implementation depends on the target microcontroller and platform.

## Full Buffer Policy

The library uses a Reject Policy.

When the buffer is full, `rb_put()` rejects the new byte and returns `false`.

Existing unread data remains unchanged. The library never overwrites the oldest stored byte.

This behaviour prevents silent data loss and allows the application to handle full-buffer conditions explicitly.

## Project Structure

```text
c-ring-buffer/
├── include/
│   └── ring_buffer.h
├── src/
│   └── ring_buffer.c
├── tests/
│   └── test_ring_buffer.c
├── .gitignore
├── DESIGN.md
├── REQUIREMENTS.md
├── Makefile
└── README.md
```

## Prerequisites

- GCC compiler.
- MinGW on Windows or GCC on Linux.
- GNU Make or MinGW Make.

## Build

Clone the repository:

```bash
git clone https://github.com/youseframimohamed/c-ring-buffer.git
cd c-ring-buffer
```

Build the project:

```bash
make
```

On Windows with MinGW:

```powershell
mingw32-make
```

## Run Tests

Using Make:

```bash
make test
```

On Windows with MinGW:

```powershell
mingw32-make test
```

Run tests with AddressSanitizer and UndefinedBehaviorSanitizer on Linux or WSL:

```bash
make sanitize
```

## Clean

Remove generated executable files:

```bash
make clean
```

On Windows with MinGW:

```powershell
mingw32-make clean
```

## Interrupt Safety

The library does not provide built-in thread or interrupt synchronisation.

Concurrent access between an ISR and the main application requires platform-specific critical-section protection because both `rb_put()` and `rb_get()` modify the shared `count` variable.

The `volatile` keyword alone does not guarantee safe concurrent access.

Platform critical-section functions must provide the appropriate compiler and CPU ordering guarantees for the target environment.

## API

| Function | Description | Return value |
|---|---|---|
| `rb_init()` | Initialise the ring buffer. | `true` on success; otherwise `false`. |
| `rb_put()` | Insert one byte into the buffer. | `true` on success; `false` if invalid or full. |
| `rb_get()` | Retrieve one byte from the buffer. | `true` on success; `false` if invalid or empty. |
| `rb_is_empty()` | Check whether the buffer is empty. | `true` if empty; otherwise `false`. |
| `rb_is_full()` | Check whether the buffer is full. | `true` if full; otherwise `false`. |
| `rb_count()` | Return the number of stored bytes. | Current count; `0` if invalid. |

For the state-checking functions, `false` may also indicate an invalid buffer.

## Testing

The project includes automated tests covering:

- Initialisation and invalid arguments.
- Basic insertion and retrieval.
- Empty and full states.
- Buffer occupancy.
- Wrap-around behaviour.
- Repeated read and write operations.
- Single-byte capacity.
- NULL pointer handling.
- Full buffer state when head equals tail.
- Corrupted internal state handling.
- 10,000 pseudo-random operations checked against a reference model.
- Rejection of new data when the buffer is full.

All twelve test groups pass successfully.

## Test Results

### Windows (MinGW)

Command:

```powershell
mingw32-make test
```

Results:

```text
Running Ring Buffer Reliability Tests...

test_init: PASSED
test_put_get: PASSED
test_empty_full: PASSED
test_count: PASSED
test_wrap_around: PASSED
test_repeated_operations: PASSED
test_single_capacity: PASSED
test_null_pointers: PASSED
test_full_when_head_equals_tail: PASSED
test_corrupted_state: PASSED
test_random_operations_against_model: PASSED
test_reject_policy_keeps_oldest_data: PASSED

All 12 tests passed successfully!
```

### Linux (Ubuntu on WSL)

Command:

```bash
make sanitize
```

Built with AddressSanitizer and UndefinedBehaviorSanitizer.

Results:

```text
Running Ring Buffer Reliability Tests...

test_init: PASSED
test_put_get: PASSED
test_empty_full: PASSED
test_count: PASSED
test_wrap_around: PASSED
test_repeated_operations: PASSED
test_single_capacity: PASSED
test_null_pointers: PASSED
test_full_when_head_equals_tail: PASSED
test_corrupted_state: PASSED
test_random_operations_against_model: PASSED
test_reject_policy_keeps_oldest_data: PASSED

All 12 tests passed successfully!
```

No AddressSanitizer or UndefinedBehaviorSanitizer errors were reported.

## Design

The implementation uses a fixed-size circular buffer with separate head and tail indices and a count variable to distinguish full and empty states.

For further implementation details, see [DESIGN.md](DESIGN.md).

## Requirements Specification

See [REQUIREMENTS.md](REQUIREMENTS.md) for the project's functional and non-functional requirements.