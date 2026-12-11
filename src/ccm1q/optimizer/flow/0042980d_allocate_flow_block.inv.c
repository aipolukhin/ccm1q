/* Inverse of allocate_flow_block (0042980d), from its code: a 144-byte block (the pool
   DAT_004a2b30) with +0x3c and +0x48 -1, +0x58 1, +0x8c, +0x88, +0x60, +0x20, +0x40,
   +0x44, +0x2c 0, its quads +0x64 and +0x74 cleared.  So a block after has those: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_flow_block(const unsigned int *block)
{
  return block[15] == 0xffffffffu && block[18] == 0xffffffffu && block[22] == 1 && !block[35] && !block[34] && !block[24] && !block[8] && !block[16] && !block[17] && !block[11]
         && inv_clear_quad_block(block + 25) && inv_clear_quad(block + 29);
}
