#ifndef FW_RINGBUFFER_H
#define FW_RINGBUFFER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Single-producer, single-consumer (SPSC) lock-free ring buffer.
 *        Capacity must be a power of 2 for fast mask wrap-around.
 */
typedef struct {
    uint8_t *buf;
    size_t   mask;
    volatile size_t head;
    volatile size_t tail;
} ringbuffer_t;

bool   ringbuffer_init(ringbuffer_t *rb, uint8_t *storage, size_t size_pow2);
size_t ringbuffer_write(ringbuffer_t *rb, const uint8_t *data, size_t len);
size_t ringbuffer_read(ringbuffer_t *rb, uint8_t *out, size_t max_len);
size_t ringbuffer_used(const ringbuffer_t *rb);
size_t ringbuffer_free(const ringbuffer_t *rb);

#ifdef __cplusplus
}
#endif

#endif /* FW_RINGBUFFER_H */
