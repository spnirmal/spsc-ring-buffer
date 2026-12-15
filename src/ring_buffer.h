#ifndef RING_BUFFER
#define RING_BUFFER

#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CAPACITY 64

typedef struct {
  uint8_t buffer[CAPACITY];
  atomic_size_t head;
  atomic_size_t tail;
} ring_buffer_t;

int buff_init(ring_buffer_t *buffer);

bool rb_isFull(ring_buffer_t *buffer);

bool rb_isEmpty(ring_buffer_t *buffer);

int rb_addToBuff(ring_buffer_t *buffer, uint8_t data);

int rb_popFromBuff(ring_buffer_t *buffer, uint8_t *store);

#endif
