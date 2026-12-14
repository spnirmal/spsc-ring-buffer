#include "ring_buffer.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint8_t buffer[CAPACITY];
size_t head = 0;
size_t tail = 0;

// int buff_init(){
//
// }

bool rb_isFull() {
  if (head == (tail + 1) % CAPACITY) {
    return true;
  }
  return false;
}

bool rb_isEmpty() {
  if (head == tail) {
    return true;
  }
  return false;
}

int rb_addToBuff(uint8_t data) {
  if (!rb_isFull()) {
    buffer[head] = data;
    head = (head + 1) % CAPACITY;
    return 1;
  }
  return 0;
}

int rb_popFromBuff(uint8_t *store) {
  if (!rb_isEmpty()) {
    *store = buffer[tail];
    tail = (tail + 1) % CAPACITY;
    return 1;
  }
  return 0;
}
