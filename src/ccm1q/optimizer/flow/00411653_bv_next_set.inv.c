/* Inverse of bv_next_set (00411653), from its code: the first set bit of the vector at or
   after the start (its chunks' words walked from the start's word), -1 for none.  So the
   value gives the starts: every one from just past the set bit before it (or 0) up to it;
   for -1, every one past the last set bit (*low, *high: [*low, *high], *high INT_MAX for
   -1).  1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_next_set(const unsigned int *vector, int value, int *low, int *high)
{
  const unsigned int *chunk;
  int base = 0, last_before = -1;
  unsigned int k;
  for ( chunk = vector; chunk; chunk = (const unsigned int *)chunk[0] )
    for ( k = 0; k < chunk[1]; ++k, base += 32 )
    {
      unsigned int bits = chunk[2 + k];
      if ( value >= 0 && base + 32 > value )
        bits &= value - base >= 32 ? ~0u : (1u << (value - base)) - 1;   /* (the bits before the value) */
      if ( value >= 0 && base > value )
        bits = 0;
      if ( bits )
        last_before = base + 31 - __builtin_clz(bits);
    }
  if ( value >= 0 && inv_bv_test_holds(vector, (unsigned int)value, 1) != 1 )
    return 0;
  *low = last_before + 1, *high = value >= 0 ? value : 0x7fffffff;
  return 1;
}
