/* Inverse of allocate_item (0042996c), from its code: a 76-byte record (the pool
   DAT_004a2b38) with +0x18 -1, +0x0c, +0x1c, +0x40, +0x44 0, its quads +0x20 and +0x30
   cleared (clear_quad_block, clear_quad), byte +0x48 0.  So a record after has those: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_item(const unsigned int *record)
{
  return record[6] == 0xffffffffu && !record[3] && !record[7] && !record[16] && !record[17] && !((const unsigned char *)record)[72]
         && inv_clear_quad_block(record + 8) && inv_clear_quad(record + 12);
}
