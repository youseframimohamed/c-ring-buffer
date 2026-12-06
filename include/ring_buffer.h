#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Ring Buffer structure.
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
 */
bool rb_init(
    RingBuffer *rb,
    uint8_t *storage,
    size_t capacity
);


/*
 * Insert one byte into the buffer.
 */
bool rb_put(
    RingBuffer *rb,
    uint8_t data
);


/*
 * Retrieve one byte from the buffer.
 */
bool rb_get(
    RingBuffer *rb,
    uint8_t *data
);


/*
 * Check whether the buffer is empty.
 */
bool rb_is_empty(
    const RingBuffer *rb
);


/*
 * Check whether the buffer is full.
 */
bool rb_is_full(
    const RingBuffer *rb
);


/*
 * Return the number of stored bytes.
 */
size_t rb_count(
    const RingBuffer *rb
);

#endif