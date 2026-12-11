/* Inverse of block_ends_in_jump (0040a31f), from its code: a block's end kind (+0x24 byte)
   2 or 7.  So the value gives the kinds: {2, 7} for 1, every other for 0 (*kinds). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_block_ends_in_jump(int value, InvValueSet *kinds)
{
  kinds->count = 2, kinds->value[0] = 2, kinds->value[1] = 7, kinds->except = !value;
}
