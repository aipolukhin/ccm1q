/* Inverse of reuse_entry_allocate (00483589), from its code: the free list's first entry
   (the list going on from its first word), or a new 20-byte block when the list is empty.
   So the ways: bit 0, the entry was the free list's head (its first word the list now);
   bit 1, a new block (the list empty, before and now). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *reuse_free_allocate_inverse __asm__("DAT_004bb8a4");

int inv_reuse_entry_allocate(void *entry)
{
  int ways = 0;
  if ( *(void **)entry == reuse_free_allocate_inverse )
    ways |= 1;
  if ( !reuse_free_allocate_inverse )
    ways |= 2;
  return ways;
}
