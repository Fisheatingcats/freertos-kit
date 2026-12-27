#include "ringbuffer.h"

static bool is_power_of_two(size_t n) {
    return (n >= 2U) && ((n & (n - 1U)) == 0U);
}

bool ringbuffer_init(ringbuffer_t *rb, uint8_t *storage, size_t size_pow2) {
    if (!rb || !storage || !is_power_of_two(size_pow2)) {
        return false;
    }
    rb->buf  = storage;
    rb->mask = size_pow2 - 1U;
    rb->head = 0U;
    rb->tail = 0U;
    return true;
}

size_t ringbuffer_used(const ringbuffer_t *rb) {
    return rb ? (rb->head - rb->tail) : 0U;
}

size_t ringbuffer_free(const ringbuffer_t *rb) {
    return rb ? ((rb->mask + 1U) - (rb->head - rb->tail)) : 0U;
}

size_t ringbuffer_write(ringbuffer_t *rb, const uint8_t *data, size_t len) {
    if (!rb || !data || len == 0U) {
        return 0U;
    }
    size_t avail = ringbuffer_free(rb);
    size_t to_write = (len < avail) ? len : avail;
    size_t head = rb->head;

    for (size_t i = 0U; i < to_write; ++i) {
        rb->buf[(head + i) & rb->mask] = data[i];
    }
    rb->head = head + to_write;
    return to_write;
}

size_t ringbuffer_read(ringbuffer_t *rb, uint8_t *out, size_t max_len) {
    if (!rb || !out || max_len == 0U) {
        return 0U;
    }
    size_t avail = ringbuffer_used(rb);
    size_t to_read = (max_len < avail) ? max_len : avail;
    size_t tail = rb->tail;

    for (size_t i = 0U; i < to_read; ++i) {
        out[i] = rb->buf[(tail + i) & rb->mask];
    }
    rb->tail = tail + to_read;
    return to_read;
}
