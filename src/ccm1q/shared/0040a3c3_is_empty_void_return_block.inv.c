/* Inverse of is_empty_void_return_block (0040a3c3), from its code: a block without flag 0x10
   (+4 byte) whose exit kind (+0x24) is 4 (a return) and whose value (+0x30) is none.  So
   the value gives those blocks (1) or the rest (0); inv_is_empty_void_return_block_holds
   reads one. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_is_empty_void_return_block_holds(const unsigned char *block, int value)
{
  return (!(block[4] & 0x10) && block[36] == 4 && !*(const unsigned int *)(block + 48)) == (value != 0);
}
