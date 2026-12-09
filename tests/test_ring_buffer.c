#include "ring_buffer.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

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
 * Test empty and full states,
 * including the reject policy.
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
    assert(rb_count(&rb) == 3);

    /* Reject new data when the buffer is full. */
    assert(rb_put(&rb, 4) == false);

    /* The buffer must remain full and unchanged. */
    assert(rb_is_full(&rb) == true);
    assert(rb_count(&rb) == 3);

    /* Existing data must remain in FIFO order. */
    assert(rb_get(&rb, &data) == true);
    assert(data == 1);

    assert(rb_get(&rb, &data) == true);
    assert(data == 2);

    assert(rb_get(&rb, &data) == true);
    assert(data == 3);

    assert(rb_is_empty(&rb) == true);
    assert(rb_count(&rb) == 0);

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

/*
 * Test wrap-around behaviour.
 */
void test_wrap_around(void)
{
    RingBuffer rb;
    uint8_t storage[3];
    uint8_t data;

    assert(rb_init(&rb, storage, 3) == true);

    assert(rb_put(&rb, 10) == true);
    assert(rb_put(&rb, 20) == true);
    assert(rb_put(&rb, 30) == true);

    assert(rb_get(&rb, &data) == true);
    assert(data == 10);

    assert(rb_get(&rb, &data) == true);
    assert(data == 20);

    assert(rb_put(&rb, 40) == true);
    assert(rb_put(&rb, 50) == true);

    assert(rb_get(&rb, &data) == true);
    assert(data == 30);

    assert(rb_get(&rb, &data) == true);
    assert(data == 40);

    assert(rb_get(&rb, &data) == true);
    assert(data == 50);

    assert(rb_is_empty(&rb) == true);

    printf("test_wrap_around: PASSED\n");
}

/*
 * Test repeated write and read operations.
 */
void test_repeated_operations(void)
{
    RingBuffer rb;
    uint8_t storage[4];
    uint8_t data;

    assert(rb_init(&rb, storage, 4) == true);

    for (uint8_t i = 0; i < 100; i++)
    {
        assert(rb_put(&rb, i) == true);
        assert(rb_get(&rb, &data) == true);
        assert(data == i);
    }

    assert(rb_count(&rb) == 0);
    assert(rb_is_empty(&rb) == true);

    printf("test_repeated_operations: PASSED\n");
}

/*
 * Test a buffer with capacity of one byte.
 */
void test_single_capacity(void)
{
    RingBuffer rb;
    uint8_t storage[1];
    uint8_t data;

    assert(rb_init(&rb, storage, 1) == true);

    assert(rb_put(&rb, 100) == true);
    assert(rb_is_full(&rb) == true);

    assert(rb_put(&rb, 200) == false);

    assert(rb_count(&rb) == 1);

    assert(rb_get(&rb, &data) == true);
    assert(data == 100);

    assert(rb_is_empty(&rb) == true);

    printf("test_single_capacity: PASSED\n");
}

/*
 * Test NULL pointer handling.
 */
void test_null_pointers(void)
{
    RingBuffer rb;
    uint8_t storage[3];
    uint8_t data;

    assert(rb_init(&rb, storage, 3) == true);

    assert(rb_put(NULL, 10) == false);

    assert(rb_get(NULL, &data) == false);
    assert(rb_get(&rb, NULL) == false);

    assert(rb_is_empty(NULL) == false);
    assert(rb_is_full(NULL) == false);

    assert(rb_count(NULL) == 0);

    printf("test_null_pointers: PASSED\n");
}

/*
 * Test a full buffer where head equals tail after wrap-around.
 */
void test_full_when_head_equals_tail(void)
{
    RingBuffer rb;
    uint8_t storage[3];
    uint8_t data;

    assert(rb_init(&rb, storage, 3) == true);

    assert(rb_put(&rb, 1) == true);
    assert(rb_put(&rb, 2) == true);
    assert(rb_put(&rb, 3) == true);

    assert(rb_get(&rb, &data) == true);
    assert(data == 1);

    assert(rb_put(&rb, 4) == true);

    assert(rb.head == rb.tail);
    assert(rb_is_full(&rb) == true);
    assert(rb_is_empty(&rb) == false);
    assert(rb_count(&rb) == 3);

    assert(rb_put(&rb, 5) == false);

    assert(rb_get(&rb, &data) == true);
    assert(data == 2);

    assert(rb_get(&rb, &data) == true);
    assert(data == 3);

    assert(rb_get(&rb, &data) == true);
    assert(data == 4);

    assert(rb_is_empty(&rb) == true);

    printf("test_full_when_head_equals_tail: PASSED\n");
}

/*
 * Test rejection of operations on a corrupted buffer state.
 */
void test_corrupted_state(void)
{
    RingBuffer rb;
    uint8_t storage[4];
    uint8_t data = 0xAA;

    assert(rb_init(&rb, storage, 4) == true);

    rb.head = 99;

    assert(rb_put(&rb, 1) == false);
    assert(rb_get(&rb, &data) == false);
    assert(data == 0xAA);
    assert(rb_count(&rb) == 0);

    printf("test_corrupted_state: PASSED\n");
}

/*
 * Compare ring buffer operations against a reference model.
 */
void test_random_operations_against_model(void)
{
    RingBuffer rb;
    uint8_t storage[7];
    uint8_t model[7];

    size_t model_count = 0;

    uint32_t seed = 12345u;
    uint8_t data;

    assert(rb_init(&rb, storage, sizeof(storage)) == true);

    for (int i = 0; i < 10000; i++)
    {
        seed = seed * 1103515245u + 12345u;

        if ((seed >> 16) & 1u)
        {
            uint8_t value = (uint8_t)(seed >> 8);

            if (model_count < sizeof(model))
            {
                assert(rb_put(&rb, value) == true);

                model[model_count++] = value;
            }
            else
            {
                assert(rb_put(&rb, value) == false);
            }
        }
        else if (model_count > 0)
        {
            assert(rb_get(&rb, &data) == true);
            assert(data == model[0]);

            memmove(model, model + 1, --model_count);
        }
        else
        {
            assert(rb_get(&rb, &data) == false);
        }

        assert(rb_count(&rb) == model_count);
    }

    printf("test_random_operations_against_model: PASSED\n");
}

/*
 * Full-buffer policy: reject the new byte, never overwrite the oldest.
 */
void test_reject_policy_keeps_oldest_data(void)
{
    RingBuffer rb = {0};
    uint8_t storage[2];
    uint8_t data;

    assert(rb_init(&rb, storage, sizeof(storage)) == true);
    assert(rb_put(&rb, 11) == true);
    assert(rb_put(&rb, 22) == true);

    assert(rb_put(&rb, 33) == false);
    assert(rb_put(&rb, 44) == false);

    assert(rb_get(&rb, &data) == true);
    assert(data == 11);

    assert(rb_get(&rb, &data) == true);
    assert(data == 22);

    assert(rb_get(&rb, &data) == false);

    printf("test_reject_policy_keeps_oldest_data: PASSED\n");
}

int main(void)
{
    printf("Running Ring Buffer Reliability Tests...\n\n");

    test_init();
    test_put_get();
    test_empty_full();
    test_count();

    test_wrap_around();
    test_repeated_operations();
    test_single_capacity();
    test_null_pointers();

    test_full_when_head_equals_tail();
    test_corrupted_state();
    test_random_operations_against_model();
    test_reject_policy_keeps_oldest_data();

    printf("\nAll 12 tests passed successfully!\n");

    return 0;
}