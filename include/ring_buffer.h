#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Ring Buffer structure.
 *
 * The buffer uses caller-provided storage.
 * The storage must remain valid for the entire
 * lifetime of the RingBuffer instance.
 */
typedef struct
{
    uint8_t *buffer;

    size_t capacity;
    size_t head;
    size_t tail;
    size_t count;

} RingBuffer;


/*
 * Initialise the ring buffer.
 *
 * Parameters:
 *   rb       - Pointer to the RingBuffer instance.
 *   storage  - Caller-provided memory area.
 *   capacity - Number of bytes available in storage.
 *
 * Returns:
 *   true  - Initialisation successful.
 *   false - Invalid arguments.
 *
 * Note:
 *   The caller is responsible for keeping storage
 *   valid while the ring buffer is in use.
 */
bool rb_init(
    RingBuffer *rb,
    uint8_t *storage,
    size_t capacity
);


/*
 * Insert one byte into the buffer.
 *
 * Returns:
 *   true  - Byte inserted successfully.
 *   false - Invalid buffer or buffer is full.
 */
bool rb_put(
    RingBuffer *rb,
    uint8_t data
);


/*
 * Retrieve one byte from the buffer.
 *
 * Returns:
 *   true  - Byte retrieved successfully.
 *   false - Invalid arguments or buffer is empty.
 */
bool rb_get(
    RingBuffer *rb,
    uint8_t *data
);


/*
 * Check whether the buffer is empty.
 *
 * Returns:
 *   true  - Buffer is valid and empty.
 *   false - Buffer is full, contains data,
 *           or the buffer is invalid.
 */
bool rb_is_empty(
    const RingBuffer *rb
);


/*
 * Check whether the buffer is full.
 *
 * Returns:
 *   true  - Buffer is valid and full.
 *   false - Buffer is not full or is invalid.
 */
bool rb_is_full(
    const RingBuffer *rb
);


/*
 * Return the number of stored bytes.
 *
 * Returns:
 *   Number of stored bytes.
 *   Returns 0 if the buffer is invalid.
 */
size_t rb_count(
    const RingBuffer *rb
);

#endif
