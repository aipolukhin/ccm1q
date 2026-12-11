/* Inverse of is_empty_fall_block (0040a40a), from its code: a block without flag 0x10 (+4
   byte) whose end kind (+0x24) is 0 or 1.  So the value gives the blocks: those (1) or the
   rest (0); inv_is_empty_fall_block_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_is_empty_fall_block_holds(const unsigned char *block, int value)
{
  return (!(block[4] & 0x10) && (block[36] == 0 || block[36] == 1)) == (value != 0);
}
