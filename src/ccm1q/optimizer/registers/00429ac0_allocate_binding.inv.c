/* Inverse of allocate_binding (00429ac0), from its code: a 96-byte block (bufd_ptrs of
   DAT_004a2b30: memory, no data) with its ordinal (+0x24) -1 and redirect (+0x20) 0.  So a
   block after has those: 1 (the rest as the pool left it), else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_binding(const unsigned int *block)
{
  return block && (int)block[9] == -1 && !block[8];
}
