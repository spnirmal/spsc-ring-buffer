#include "ring_buffer.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/types.h>

int main() {
  ring_buffer_t buffer;

  buff_init(&buffer);

  for (uint8_t i = 0; i < 65; i++) {
    rb_addToBuff(&buffer, i);
    printf("%d\n", i);
  }

  for (uint8_t i = 0; i < 65; i++) {
    uint8_t store;
    rb_popFromBuff(&buffer, &store);
    printf("%d\n", store);
  }

  return 0;
}
