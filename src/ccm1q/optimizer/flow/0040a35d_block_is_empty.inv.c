/* Inverse of block_is_empty (0040a35d), from its code: a block's flags (+4 byte) without
   0x10.  So the value gives the flag bit: clear for 1, set for 0 (*care 0x10, *bits). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_block_is_empty(int value, unsigned int *care, unsigned int *bits)
{
  *care = 0x10, *bits = value ? 0 : 0x10;
}
