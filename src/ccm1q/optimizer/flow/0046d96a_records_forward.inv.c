/* Inverse of records_forward (0046d96a), from its code: from the block's first statement
   (+0x18) on (+4): its bitmaps made when missing (+0x20, +0x24); its in (+0x20) the block's
   in (+0x64) for the first, else its previous's out (+0x24); its out its in without +0x2c,
   with +0x28.  So every statement after reads so: 1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

static int same(const unsigned int *a, const unsigned int *b)
{
  for ( ; a && b; a = (const unsigned int *)a[0], b = (const unsigned int *)b[0] )
    if ( a[1] != b[1] || memcmp(a + 2, b + 2, 4 * a[1]) )
      return 0;
  return !a && !b;
}

static int through(const unsigned int *out, const unsigned int *in, const unsigned int *minus, const unsigned int *plus)
{
  unsigned int k;
  for ( ; out; out = (const unsigned int *)out[0], in = (const unsigned int *)in[0], minus = (const unsigned int *)minus[0], plus = (const unsigned int *)plus[0] )
    for ( k = 0; k < out[1]; ++k )
      if ( out[2 + k] != ((in[2 + k] & ~minus[2 + k]) | plus[2 + k]) )
        return 0;
  return 1;
}

int inv_records_forward(const unsigned int *block)
{
  const unsigned int *statement;
  int first = 1;
  for ( statement = (const unsigned int *)block[6]; statement; statement = (const unsigned int *)statement[1], first = 0 )
    if ( !same((const unsigned int *)statement[8], first ? (const unsigned int *)block[25] : (const unsigned int *)((const unsigned int *)statement[2])[9])
         || !through((const unsigned int *)statement[9], (const unsigned int *)statement[8], (const unsigned int *)statement[11], (const unsigned int *)statement[10]) )
      return 0;
  return 1;
}
