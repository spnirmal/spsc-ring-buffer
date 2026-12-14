#include "ring_buffer.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

int main() {
  ring_buffer_t buffer;

  buff_init(&buffer);
  rb_addToBuff(&buffer, 1);

  rb_addToBuff(&buffer, 2);

  rb_addToBuff(&buffer, 3);

  rb_addToBuff(&buffer, 4);

  uint8_t store;

  rb_popFromBuff(&buffer, &store);
  printf("%d", store);

  rb_popFromBuff(&buffer, &store);
  printf("%d", store);

  rb_popFromBuff(&buffer, &store);
  printf("%d", store);

  rb_popFromBuff(&buffer, &store);
  printf("%d", store);

  return 0;
}
