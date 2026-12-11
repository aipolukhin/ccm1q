/* Inverse of rd_repair_block (0046d3fd), from its code: under opt_30 (opt_5b a note) the
   block's bitmaps +0x6c and +0x70 cleared (none: the template error); back from its last
   statement (+0x1c, by +8): the union of their +0x2c so far, each one's +0x28 without it
   into +0x6c, its +0x28 and +0x2c into +0x70; then +0x70 without +0x6c.  So the bitmaps
   after are read by the same unions (their words before any): 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_30_repair __asm__("DAT_004be670");

int inv_rd_repair_block(const unsigned int *block)
{
  static unsigned int seen[4096], first[4096], all[4096];
  const unsigned int *statement, *a = (const unsigned int *)block[27], *b = (const unsigned int *)block[28], *chunk;
  int words = 0, k;
  if ( !opt_30_repair )
    return 1;
  for ( chunk = a; chunk; chunk = (const unsigned int *)chunk[0] )
    words += (int)chunk[1];
  if ( words > 4096 )
    return -1;
  memset(seen, 0, 4u * (unsigned int)words), memset(first, 0, 4u * (unsigned int)words), memset(all, 0, 4u * (unsigned int)words);
  for ( statement = (const unsigned int *)block[7]; statement; statement = (const unsigned int *)statement[2] )
  {
    const unsigned int *defined = (const unsigned int *)statement[11], *used = (const unsigned int *)statement[10];
    unsigned int w;
    for ( k = 0; defined && used; defined = (const unsigned int *)defined[0], used = (const unsigned int *)used[0] )
      for ( w = 0; w < defined[1]; ++w, ++k )
        seen[k] |= defined[2 + w], first[k] |= used[2 + w] & ~seen[k], all[k] |= used[2 + w] | defined[2 + w];
  }
  for ( k = 0, chunk = a; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int w;
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( chunk[2 + w] != first[k] )
        return 0;
  }
  for ( k = 0, chunk = b; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int w;
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( chunk[2 + w] != (all[k] & ~first[k]) )
        return 0;
  }
  return 1;
}
