/* Inverse of set_jump_target (00409767), from its code: a block (none: nothing) gets the
   target at +0x28 and the target one more predecessor (add_predecessors).  So the block
   after gives the target (its +0x28; the word before any) and the target's count before
   (one less).  1 with *target, *count_before; 0 for no block. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_jump_target(const unsigned int *block, const unsigned int **target, int *count_before)
{
  *target = block ? (const unsigned int *)block[10] : 0, *count_before = 0;
  if ( !block || !*target )
    return 0;
  *count_before = (int)(*target)[2] - 1;
  return 1;
}
