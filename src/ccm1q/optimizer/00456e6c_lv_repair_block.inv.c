/* Inverse of lv_repair_block (00456e6c), from its code: under opt_30 (opt_5b a note) the
   block's bitmaps +0x80 and +0x7c cleared (none: the template error); along its statements
   (+0x18, by +4) the unions of their +0x38 and of their +0x3c so far: each one's +0x3c
   without the first union into +0x80, its +0x38 without the second into +0x7c.  So the
   bitmaps after are read by the same unions: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char opt_30_lv __asm__("DAT_004be670");

int inv_lv_repair_block(const unsigned int *block)
{
  static unsigned int defined[4096], used[4096], into80[4096], into7c[4096];
  const unsigned int *statement, *chunk;
  int words = 0, k;
  if ( !opt_30_lv )
    return 1;
  for ( chunk = (const unsigned int *)block[32]; chunk; chunk = (const unsigned int *)chunk[0] )
    words += (int)chunk[1];
  if ( words > 4096 )
    return -1;
  memset(defined, 0, 4u * (unsigned int)words), memset(used, 0, 4u * (unsigned int)words), memset(into80, 0, 4u * (unsigned int)words), memset(into7c, 0, 4u * (unsigned int)words);
  for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1] )
  {
    const unsigned int *d = (const unsigned int *)statement[14], *u = (const unsigned int *)statement[15];
    unsigned int w;
    for ( k = 0; d && u; d = (const unsigned int *)d[0], u = (const unsigned int *)u[0] )
      for ( w = 0; w < d[1]; ++w, ++k )
        defined[k] |= d[2 + w], used[k] |= u[2 + w], into80[k] |= u[2 + w] & ~defined[k], into7c[k] |= d[2 + w] & ~used[k];
  }
  for ( k = 0, chunk = (const unsigned int *)block[32]; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int w;
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( chunk[2 + w] != into80[k] )
        return 0;
  }
  for ( k = 0, chunk = (const unsigned int *)block[31]; chunk; chunk = (const unsigned int *)chunk[0] )
  {
    unsigned int w;
    for ( w = 0; w < chunk[1]; ++w, ++k )
      if ( chunk[2 + w] != into7c[k] )
        return 0;
  }
  return 1;
}
