/* Inverse of live_out_backward (00457909), from its code: from the block's last statement
   (+0x1c) back (+8): its bitmaps made when missing (bv_new: +0x30, +0x34); its out (+0x34)
   the block's out (+0x78) for the last, else its next's in (+0x30); its in its out without
   +0x3c, with +0x38.  So every statement after reads so (the words before any: copied over):
   1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int same(const unsigned int *a, const unsigned int *b)
{
  unsigned int k;
  for ( ; a && b; a = (const unsigned int *)a[0], b = (const unsigned int *)b[0] )
    if ( a[1] != b[1] || memcmp(a + 2, b + 2, 4 * a[1]) )
      return 0;
  return !a && !b;
}

static int through(const unsigned int *in, const unsigned int *out, const unsigned int *minus, const unsigned int *plus)
{
  unsigned int k;
  for ( ; in; in = (const unsigned int *)in[0], out = (const unsigned int *)out[0], minus = (const unsigned int *)minus[0], plus = (const unsigned int *)plus[0] )
    for ( k = 0; k < in[1]; ++k )
      if ( in[2 + k] != ((out[2 + k] & ~minus[2 + k]) | plus[2 + k]) )
        return 0;
  return 1;
}

int inv_live_out_backward(const unsigned int *block)
{
  const unsigned int *statement;
  int first = 1;
  for ( statement = (const unsigned int *)block[7]; statement; statement = (const unsigned int *)statement[2], first = 0 )
    if ( !same((const unsigned int *)statement[13], first ? (const unsigned int *)block[30] : (const unsigned int *)((const unsigned int *)statement[1])[12])
         || !through((const unsigned int *)statement[12], (const unsigned int *)statement[13], (const unsigned int *)statement[15], (const unsigned int *)statement[14]) )
      return 0;
  return 1;
}
