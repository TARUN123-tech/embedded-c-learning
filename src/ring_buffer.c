#include "ring_buffer.h"
void rb_init(RingBuffer *rb) { *rb = (RingBuffer){0}; }
bool rb_is_empty(const RingBuffer *rb) { return rb->count == 0; }
bool rb_is_full(const RingBuffer *rb) { return rb->count == RB_CAPACITY; }
bool rb_push(RingBuffer *rb, uint8_t value) {
    if (rb_is_full(rb)) return false;
    rb->data[rb->head] = value;
    rb->head = (rb->head + 1u) % RB_CAPACITY;
    ++rb->count;
    return true;
}
bool rb_pop(RingBuffer *rb, uint8_t *value) {
    if (rb_is_empty(rb)) return false;
    *value = rb->data[rb->tail];
    rb->tail = (rb->tail + 1u) % RB_CAPACITY;
    --rb->count;
    return true;
}
