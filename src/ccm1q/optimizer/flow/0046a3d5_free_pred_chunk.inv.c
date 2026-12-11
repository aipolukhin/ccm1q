/* Inverse of free_pred_chunk (0046a3d5), from its code: the chunk pushed on the free list
   (DAT_004b8be4): its word 0 the head before.  So the head before is the chunk's word 0;
   1 when the chunk heads the list. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *pred_chunk_free_inverse __asm__("DAT_004b8be4");

int inv_free_pred_chunk(const unsigned int *chunk, const unsigned int **head_before)
{
  *head_before = (const unsigned int *)chunk[0];
  return pred_chunk_free_inverse == chunk;
}
