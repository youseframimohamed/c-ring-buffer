# C-Ring-Buffer

A lightweight circular buffer library written in C, designed for embedded systems and resource-constrained environments.

## Overview

C-Ring-Buffer provides a fixed-size FIFO (First-In, First-Out) data structure for storing and retrieving 8-bit unsigned values.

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

## Requirements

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

## Clean

Remove generated executable files:

```bash
make clean
```

On Windows with MinGW:

```powershell
mingw32-make clean
```

## API

| Function | Description |
|---|---|
| `rb_init()` | Initialise the ring buffer. |
| `rb_put()` | Insert one byte into the buffer. |
| `rb_get()` | Retrieve one byte from the buffer. |
| `rb_is_empty()` | Check whether the buffer is empty. |
| `rb_is_full()` | Check whether the buffer is full. |
| `rb_count()` | Return the number of stored bytes. |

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

All eight test groups currently pass.

## Design

The implementation uses a fixed-size circular buffer with separate head and tail indices and a count variable to distinguish full and empty states.

For further implementation details, see [DESIGN.md](DESIGN.md).

## Requirements Specification

See [REQUIREMENTS.md](REQUIREMENTS.md) for the project's functional and non-functional requirements.

## Licence

This project is available under the MIT Licence.