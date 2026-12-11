/* Inverse of alloc_action (0042991e), from its code: a 44-byte block (bufd_ptrs of
   DAT_004a2b38) with +0x0c and +0x10 0 and flags (+0x14) 4.  So a block after has those. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_alloc_action(const unsigned char *block)
{
  return block && !*(const unsigned int *)(block + 12) && !*(const unsigned int *)(block + 16) && block[20] == 4;
}
