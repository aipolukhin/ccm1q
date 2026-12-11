/* Inverse of allocate_index_chunk (00429ca3), from its code: a 256-byte block (bufd_ptrs of
   DAT_004a2b40) with its link 0 and its count (+4 word) 0.  So a block after has those: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_index_chunk(const unsigned int *block)
{
  return block && !block[0] && !*(const unsigned short *)(block + 1);
}
