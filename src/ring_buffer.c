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
  if (buffer != NULL && buffer->tail == ((buffer->head + 1) & (CAPACITY - 1))) {
    return true;
  }
  return false;
}

bool rb_isEmpty(ring_buffer_t *buffer) {
  if (buffer != NULL && buffer->head == buffer->tail) {
    return true;
  }
  return false;
}

int rb_addToBuff(ring_buffer_t *buffer, uint8_t data) {
  if (!rb_isFull(buffer)) {
    buffer->buffer[buffer->head] = data;
    buffer->head = (buffer->head + 1) & (CAPACITY - 1);
    return 1;
  }
  return 0;
}

int rb_popFromBuff(ring_buffer_t *buffer, uint8_t *store) {
  if (!rb_isEmpty(buffer) && store != NULL) {
    *store = buffer->buffer[buffer->tail];
    buffer->tail = (buffer->tail + 1) & (CAPACITY - 1);
    return 1;
  }
  return 0;
}
