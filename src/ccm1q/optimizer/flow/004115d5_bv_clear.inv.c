/* Inverse of bv_clear (004115d5), from its code: every word of the vector's chunks 0.  So
   the words before any (the chunks' counts kept); 1 when they are 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_clear(const unsigned int *vector)
{
  unsigned int k;
  for ( ; vector; vector = (const unsigned int *)vector[0] )
    for ( k = 0; k < vector[1]; ++k )
      if ( vector[2 + k] )
        return 0;
  return 1;
}
