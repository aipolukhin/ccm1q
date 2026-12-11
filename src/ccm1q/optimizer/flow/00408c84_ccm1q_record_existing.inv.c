/* Inverse of ccm1q_record_existing (00408c84), from its code: a block's end kind (+0x24)
   2, its flag 8 (+4) set, its +0x2c 0, the value the block.  So those before any; 1 when
   the block has them. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm1q_record_existing(const unsigned char *block)
{
  return block[36] == 2 && (block[4] & 8) && !*(const unsigned int *)(block + 44);
}
