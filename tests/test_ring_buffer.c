#include "ring_buffer.h"

#include <assert.h>
#include <stdio.h>

/*
 * Test ring buffer initialisation.
 */
void test_init(void)
{
    RingBuffer rb;
    uint8_t storage[5];

    assert(rb_init(&rb, storage, 5) == true);

    assert(rb.capacity == 5);
    assert(rb.head == 0);
    assert(rb.tail == 0);
    assert(rb.count == 0);

    assert(rb_init(NULL, storage, 5) == false);
    assert(rb_init(&rb, NULL, 5) == false);
    assert(rb_init(&rb, storage, 0) == false);

    printf("test_init: PASSED\n");
}

/*
 * Test basic write and read operations.
 */
void test_put_get(void)
{
    RingBuffer rb;
    uint8_t storage[5];
    uint8_t data;

    assert(rb_init(&rb, storage, 5) == true);

    assert(rb_put(&rb, 10) == true);
    assert(rb_put(&rb, 20) == true);
    assert(rb_put(&rb, 30) == true);

    assert(rb_get(&rb, &data) == true);
    assert(data == 10);

    assert(rb_get(&rb, &data) == true);
    assert(data == 20);

    assert(rb_get(&rb, &data) == true);
    assert(data == 30);

    printf("test_put_get: PASSED\n");
}

/*
 * Test empty and full states.
 */
void test_empty_full(void)
{
    RingBuffer rb;
    uint8_t storage[3];
    uint8_t data;

    assert(rb_init(&rb, storage, 3) == true);

    assert(rb_is_empty(&rb) == true);
    assert(rb_is_full(&rb) == false);

    assert(rb_put(&rb, 1) == true);
    assert(rb_put(&rb, 2) == true);
    assert(rb_put(&rb, 3) == true);

    assert(rb_is_full(&rb) == true);
    assert(rb_is_empty(&rb) == false);

    assert(rb_put(&rb, 4) == false);

    assert(rb_get(&rb, &data) == true);

    assert(rb_is_full(&rb) == false);

    assert(rb_get(&rb, &data) == true);
    assert(rb_get(&rb, &data) == true);

    assert(rb_is_empty(&rb) == true);
    assert(rb_get(&rb, &data) == false);

    printf("test_empty_full: PASSED\n");
}

/*
 * Test the number of stored bytes.
 */
void test_count(void)
{
    RingBuffer rb;
    uint8_t storage[4];
    uint8_t data;

    assert(rb_init(&rb, storage, 4) == true);

    assert(rb_count(&rb) == 0);

    assert(rb_put(&rb, 10) == true);
    assert(rb_count(&rb) == 1);

    assert(rb_put(&rb, 20) == true);
    assert(rb_count(&rb) == 2);

    assert(rb_get(&rb, &data) == true);
    assert(rb_count(&rb) == 1);

    assert(rb_get(&rb, &data) == true);
    assert(rb_count(&rb) == 0);

    printf("test_count: PASSED\n");
}

int main(void)
{
    printf("Running Ring Buffer Tests...\n\n");

    test_init();
    test_put_get();
    test_empty_full();
    test_count();

    printf("\nAll tests passed successfully!\n");

    return 0;
}