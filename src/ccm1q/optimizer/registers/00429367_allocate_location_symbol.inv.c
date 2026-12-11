/* Inverse of allocate_location_symbol (00429367), from its code: a 52-byte block from the
   symbol pool with its words +0, +4, +0x0c 0, halfwords +0x10, +0x12 0, class (+0x14) 81,
   +0x15 0, flags (+8) 64, bytes +0x18, +0x19 0, +0x20 0 and an empty name (+0x30).  So a
   block after has those: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_location_symbol(const unsigned char *block)
{
  const unsigned int *w = (const unsigned int *)block;
  return block && !w[0] && !w[1] && !w[3] && !*(const unsigned short *)(block + 16) && !*(const unsigned short *)(block + 18) && block[20] == 81 && !block[21]
         && w[2] == 64 && !block[24] && !block[25] && !w[8] && !block[48];
}
