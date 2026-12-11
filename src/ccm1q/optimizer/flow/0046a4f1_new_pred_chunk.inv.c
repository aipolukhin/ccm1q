/* Inverse of new_pred_chunk (0046a4f1), from its code: a chunk popped from the free list
   (DAT_004b8be4) or, the list empty, allocated (allocate_block28_3c); its count (+4
   halfword) and link (word 0) 0.  So the chunk gives the free list before, by ways: (1)
   popped (the chunk its head, its next the head now); (2) allocated (the list empty, before
   and now).  The ways, 0 when its fields are not those. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *pred_chunk_free_new __asm__("DAT_004b8be4");

int inv_new_pred_chunk(const unsigned int *chunk)
{
  if ( chunk[0] || *(const unsigned short *)(chunk + 1) )
    return 0;
  return 1 | (pred_chunk_free_new ? 0 : 2);
}
