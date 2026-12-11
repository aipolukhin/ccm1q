/* Inverse of release_counted_block (0048eced), from its code: the allocated byte count
   (allocated_bytes) lowered by the block size, the block freed (its bytes gone, the first
   argument unused).  So the count before is the count and the size. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int allocated_bytes_inverse __asm__("DAT_004bb910");

int inv_release_counted_block(int block_size)
{
  return allocated_bytes_inverse += block_size;
}
