/* Inverse of is_empty_jump_block (0040a386), from its code: a block without flag 0x10 (+4
   byte) whose end kind (+0x24) is 2 or 7 (block_ends_in_jump).  So the value gives those
   blocks (1) or the rest (0); inv_is_empty_jump_block_holds reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_is_empty_jump_block_holds(const unsigned char *block, int value)
{
  return (!(block[4] & 0x10) && (block[36] == 2 || block[36] == 7)) == (value != 0);
}
