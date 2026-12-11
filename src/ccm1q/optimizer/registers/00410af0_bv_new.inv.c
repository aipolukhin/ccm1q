/* Inverse of bv_new (00410af0), from its code: (extent / 32) + 1 words in chunks of 510
   but the last (allocate_bitmap), all the fill (-1 for fill_ones nonzero, else 0), the
   last word the mask of the extent's low five bits ((1 << r) - 1; 0 without fill).  So a
   vector of W words gives the arguments, by ways: (1) fill_ones nonzero, the words before
   the last -1 and the last a mask of r < 32 bits: the extent 32 (W - 1) + r
   (*fill_extent); (2) fill_ones 0, every word 0: the extent any in [32 (W - 1), 32 W - 1]
   (*low, *high).  (One zero word is both: fill with extent 0.)  The ways, 0 when the
   vector is not one bv_new makes. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_new(const unsigned int *vector, unsigned int *fill_extent, unsigned int *low, unsigned int *high)
{
  const unsigned int *chunk, *last = 0;
  unsigned int words = 0, k, body = 0, end, r;
  int ways = 0;
  for ( chunk = vector; chunk; last = chunk, chunk = (const unsigned int *)chunk[0] )
  {
    if ( !chunk[1] || chunk[1] > 510 || (last && last[1] != 510) )
      return 0;
    for ( k = 0; k < chunk[1]; ++k, ++words )
      if ( (chunk[0] || k + 1 < chunk[1]) && (words ? chunk[2 + k] != body : (body = chunk[2 + k], body && body != ~0u)) )
        return 0;   /* (a word before the last: the fill, the first one's) */
  }
  if ( !last )
    return 0;
  end = last[1 + last[1]], r = (unsigned int)__builtin_popcount(end);
  if ( (words == 1 || body == ~0u) && !(end & (end + 1)) && end != ~0u )
    *fill_extent = 32 * (words - 1) + r, ways |= 1;
  if ( (words == 1 || !body) && !end )
    *low = 32 * (words - 1), *high = 32 * words - 1, ways |= 2;
  return ways;
}
