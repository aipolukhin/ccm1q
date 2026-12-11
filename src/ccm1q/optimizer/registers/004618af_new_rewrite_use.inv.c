/* Inverse of new_rewrite_use (004618af), from its code: a record popped from the free list
   (DAT_004b8794: its word 0 the next, kept) or, with the list empty, allocated
   (allocate_rewrite_use); its fields +0x0c..+0x27 cleared.  So the
   record after and the list give the list before, by ways: (1) popped: the record was the
   head, its next the head now; (2) allocated: the list empty before and now.  The ways, 0
   when the fields are not cleared. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *rewrite_use_free __asm__("DAT_004b8794");

int inv_new_rewrite_use(const unsigned char *record)
{
  static const unsigned char cleared[] = {0x0c, 0x10, 0x14, 0x18, 0x1c};
  unsigned int k;
  int ways = 0;
  for ( k = 0; k < sizeof(cleared); ++k )
    if ( *(const unsigned int *)(record + cleared[k]) )
      return 0;
  for ( k = 0x20; k < 0x28; ++k )
    if ( record[k] )
      return 0;
  if ( *(const unsigned int *const *)record == rewrite_use_free )
    ways |= 1;
  if ( !rewrite_use_free )
    ways |= 2;
  return ways;
}
