/* Inverse of block_count_expected (0040a2b2), from its code: 0 for a block with flag 0x20;
   with flag 2 its count (+8) being 0, else being 1.  So the blocks giving a value are read
   by that (inv_block_count_expected_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_block_count_expected_holds(const unsigned int *block, int value)
{
  int got = block[1] & 0x20 ? 0 : block[1] & 2 ? block[2] == 0 : block[2] == 1;
  return got == (value != 0);
}
