/* Inverse of clear_use_list (00461c24), from its code: each use of the context's list
   (+0x1c) freed in order (free_rewrite_use: pushed on the free list DAT_004b8794), the list
   0.  So the list before is the free list's first k uses in reverse order (their links
   lost: the pushes'), k any up to the free list's length: inv_clear_use_list_member reads
   a list before (its uses in order) as the free list's start reversed.  1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free_clear __asm__("DAT_004b8794");

int inv_clear_use_list_member(const unsigned char *context, const unsigned int *const *before, int count)
{
  const unsigned int *at = rewrite_use_free_clear;
  int k;
  if ( *(const unsigned int *)(context + 28) )
    return 0;
  for ( k = count - 1; k >= 0; --k, at = (const unsigned int *)at[0] )
    if ( !at || at != before[k] )
      return 0;
  return 1;
}
