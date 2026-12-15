#include "ring_buffer.h"
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

int buff_init(ring_buffer_t *buffer) {
  if (buffer != NULL) {
    atomic_init(&buffer->head, 0);
    atomic_init(&buffer->tail, 0);
    return 1;
  }
  return 0;
}

bool rb_isFull(ring_buffer_t *buffer) {
  if (buffer != NULL) {
    size_t h = atomic_load_explicit(&buffer->head, memory_order_acquire);
    size_t t = atomic_load_explicit(&buffer->tail, memory_order_acquire);

    if (((h - t) == CAPACITY)) {
      return true;
    }
  }
  return false;
}

bool rb_isEmpty(ring_buffer_t *buffer) {
  if (buffer != NULL) {
    size_t h = atomic_load_explicit(&buffer->head, memory_order_acquire);
    size_t t = atomic_load_explicit(&buffer->tail, memory_order_acquire);

    if (h == t) {
      return true;
    }
  }
  return false;
}

int rb_addToBuff(ring_buffer_t *buffer, uint8_t data) {
  size_t h = atomic_load_explicit(&buffer->head, memory_order_relaxed);
  size_t t = atomic_load_explicit(&buffer->tail, memory_order_acquire);

  if ((h - t) != CAPACITY) {
    buffer->buffer[(h & (CAPACITY - 1))] = data;
    atomic_fetch_add_explicit(&buffer->head, 1, memory_order_release);
    return 1;
  }
  return 0;
}

int rb_popFromBuff(ring_buffer_t *buffer, uint8_t *store) {

  size_t t = atomic_load_explicit(&buffer->tail, memory_order_relaxed);
  size_t h = atomic_load_explicit(&buffer->head, memory_order_acquire);

  if (t != h && store != NULL) {
    *store = buffer->buffer[(t & (CAPACITY - 1))];
    atomic_fetch_add_explicit(&buffer->tail, 1, memory_order_release);
    return 1;
  }
  return 0;
}
