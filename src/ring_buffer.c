#include "ring_buffer.h"

/*
 * Validate the internal state of the ring buffer.
 */
static bool rb_is_valid(const RingBuffer *rb)
{
    if (rb == NULL || rb->buffer == NULL || rb->capacity == 0)
    {
        return false;
    }

    if (rb->head >= rb->capacity ||
        rb->tail >= rb->capacity ||
        rb->count > rb->capacity)
    {
        return false;
    }

    return true;
}


/*
 * Initialise the ring buffer.
 *
 * The storage memory is provided by the caller
 * and must remain valid while the buffer is in use.
 */
bool rb_init(
    RingBuffer *rb,
    uint8_t *storage,
    size_t capacity
)
{
    if (rb == NULL || storage == NULL || capacity == 0)
    {
        return false;
    }

    rb->buffer = storage;
    rb->capacity = capacity;

    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;

    return true;
}


/*
 * Insert one byte into the buffer.
 */
bool rb_put(
    RingBuffer *rb,
    uint8_t data
)
{
    if (!rb_is_valid(rb))
    {
        return false;
    }

    if (rb->count == rb->capacity)
    {
        return false;
    }

    rb->buffer[rb->head] = data;

    rb->head = (rb->head + 1) % rb->capacity;

    rb->count++;

    return true;
}


/*
 * Retrieve one byte from the buffer.
 */
bool rb_get(
    RingBuffer *rb,
    uint8_t *data
)
{
    if (!rb_is_valid(rb) || data == NULL)
    {
        return false;
    }

    if (rb->count == 0)
    {
        return false;
    }

    *data = rb->buffer[rb->tail];

    rb->tail = (rb->tail + 1) % rb->capacity;

    rb->count--;

    return true;
}


/*
 * Check whether the buffer is empty.
 */
bool rb_is_empty(
    const RingBuffer *rb
)
{
    if (!rb_is_valid(rb))
    {
        return false;
    }

    return (rb->count == 0);
}


/*
 * Check whether the buffer is full.
 */
bool rb_is_full(
    const RingBuffer *rb
)
{
    if (!rb_is_valid(rb))
    {
        return false;
    }

    return (rb->count == rb->capacity);
}


/*
 * Return the number of stored bytes.
 */
size_t rb_count(
    const RingBuffer *rb
)
{
    if (!rb_is_valid(rb))
    {
        return 0;
    }

    return rb->count;
}
