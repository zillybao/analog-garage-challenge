#include "ringbuffer.h"
#include <assert.h>
#include <stdio.h>
#include <pthread.h>

#define BUFFER_CAPACITY 10
#define STRESS_N 100000

typedef struct {
    ringbuf_t *rb;
    size_t count;
    size_t pushed;
    size_t popped;
    uint32_t check_in;
    uint32_t check_out;
} spsc_args_t;

void* producer(void* arg) {
    spsc_args_t *a = arg;
    for (size_t i = 0; i < a->count; ) {
        uint8_t byte = (uint8_t) i;
        if (ringbuf_push(a->rb, byte)) {
            a->check_in += byte;
            a->pushed++;
            i++;
        }
    }
    return NULL;
}

void* consumer(void* arg) {
    spsc_args_t *a = arg;
    while (a->popped < a->count) {
        uint8_t val;
        if (ringbuf_pop(a->rb, &val)) {
            a->check_out += val;
            a->popped++;
        }
    }
    return NULL;
}

int main(){
    // init
    ringbuf_t rb1;
    uint8_t buffer[BUFFER_CAPACITY];
    ringbuf_init(&rb1, buffer, BUFFER_CAPACITY);

    // push until full
    for (uint8_t i = 0; i < BUFFER_CAPACITY - 1; i++){
        assert(ringbuf_push(&rb1, i) == true);
    }
    assert(ringbuf_push(&rb1, 0) == false);
    printf("push until full test pass\n");

    // pop until empty
    uint8_t val;
    for (uint8_t i = 0; i < BUFFER_CAPACITY - 1; i++){
        assert(ringbuf_pop(&rb1, &val) == true);
        assert(val == i);
    }
    assert(ringbuf_pop(&rb1, &val) == false);
    printf("pop until empty test pass\n");

    // half full get_used / get_free, wraparound check
    ringbuf_push(&rb1, 10);
    ringbuf_push(&rb1, 20);
    ringbuf_push(&rb1, 30);
    ringbuf_push(&rb1, 40);

    assert(rb1.head == 3);
    assert(rb1.tail == 9);
    printf("wraparound test pass\n");

    assert(ringbuf_get_used(&rb1) == 4);
    assert(ringbuf_get_free(&rb1) == 5);
    printf("get used and get free test pass\n");

    // spsc stress
    ringbuf_t rb2;
    uint8_t storage2[BUFFER_BUFFER_CAPACITY];
    ringbuf_init(&rb2, storage2, BUFFER_CAPACITY);

    spsc_args_t args = {
        .rb = &rb2,
        .count = STRESS_N,
        .pushed = 0,
        .popped = 0,
        .check_in = 0,
        .check_out = 0,
    };

    pthread_t prod, cons;
    assert(pthread_create(&prod, NULL, producer, &args) == 0);
    assert(pthread_create(&cons, NULL, consumer, &args) == 0);
    assert(pthread_join(prod, NULL) == 0);
    assert(pthread_join(cons, NULL) == 0);

    assert(args.pushed == STRESS_N);
    assert(args.popped == STRESS_N);
    assert(args.check_in == args.check_out);
    assert(ringbuf_get_used(&rb2) == 0);
    printf("spsc stress test pass\n");

    return 0;
}
