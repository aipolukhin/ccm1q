/* Inverse of multiply32 (0049655a), from its code: (high, low) := the 64-bit product of
   the two words (from their 16-bit halves).  So for the other factor the factor is the
   product divided by it, when exact and below 2^32 (1); for the other factor 0 the product
   is 0 and the factor any (2); 0 else. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_multiply32(unsigned int product_high, unsigned int product_low, unsigned int other_factor, unsigned int *factor)
{
  unsigned long long product = (unsigned long long)product_high << 32 | product_low;
  if ( !other_factor )
    return product ? 0 : 2;
  if ( product % other_factor || product / other_factor > 0xffffffffull )
    return 0;
  *factor = (unsigned int)(product / other_factor);
  return 1;
}
