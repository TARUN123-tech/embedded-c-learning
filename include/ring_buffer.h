#ifndef RING_BUFFER_H
#define RING_BUFFER_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define RB_CAPACITY 16u
/* Single-context use; callers must synchronize concurrent access. */
typedef struct { uint8_t data[RB_CAPACITY]; size_t head, tail, count; } RingBuffer;
void rb_init(RingBuffer *rb);
bool rb_push(RingBuffer *rb, uint8_t value);
bool rb_pop(RingBuffer *rb, uint8_t *value);
bool rb_is_empty(const RingBuffer *rb);
bool rb_is_full(const RingBuffer *rb);
#endif
