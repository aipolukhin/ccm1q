/* Inverse of ccm_allocate_owner (00429ceb), from its code: a 100-byte owner (the pool
   DAT_004a2b50) with its ordinal (+0x1c), membership (+0x20) and +0x4c -1, its related
   records (+0x50) and mask (+0x54) 0.  So an owner after has those: 1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_allocate_owner(const unsigned int *owner)
{
  return owner[7] == 0xffffffffu && owner[8] == 0xffffffffu && owner[19] == 0xffffffffu && !owner[20] && !owner[21];
}
