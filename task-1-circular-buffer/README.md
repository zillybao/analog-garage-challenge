# Part 1: ISR-safe circular buffer

Implement a fixed-capacity single-producer, single-consumer (SPSC) ring buffer.

- No dynamic allocation - the initializer provides backing storage as a static array or struct member
- Post-init operations should be lock-free and safe to call from an interrupt context

## Files

- `main.c` - test cases
- `ringbuffer.c` - ringbuffer module (init, push, pop, get_used, get_free)
- `ringbuffer.h` - header + `ringbuf_t` struct

## How it works

Init sets up an SPSC ring buffer over an array of size `capacity`, with head and tail both starting at the beginning. 

- **head** - used for pushes from producers
- **tail** - used for pops from consumers
- Both wrap around automatically at capacity

Full / empty:

- **full** - head is right behind the tail (one slot left empty on purpose), checked each time on pushes
- **empty** - head equals tail, checked each time on pops

Head and tail are marked `atomic` because checks for full and empty rely on reading cursors modified by both the producer and consumer, and ISRs do not guarantee that a push can execute completely before a pop ISR and vice versa. Using `atomic` for head and tail and using atomic_load and atomic_store prevent the producer/consumer from seeing partially updated values, and indicates that reads of the head or tail from the other side means the data was properly written or read before.