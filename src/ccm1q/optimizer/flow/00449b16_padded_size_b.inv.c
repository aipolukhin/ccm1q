/* Inverse of padded_size_b (00449b16), from its code: (n times (p + 100), divided by 100, plus 39)
   rounded down to 32, p opt_71 or 15, the product and the division signed product, unsigned division (32 bits).  So a
   value (a multiple of 32) gives the n whose product modulo 2^32 lies in [*low, *high]
   (100 (value - 39) .. 100 (value - 8) + 99, cut to 32 bits) for the multiplier *q: the
   family by membership (inv_padded_size_*_member), closed form; 0 when the value is not
   a multiple of 32 or below 8 (no product gives it). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern signed char opt_71_padded_size_b __asm__("DAT_004be6b1");

int inv_padded_size_b(unsigned int value, unsigned int *q, unsigned long long *low, unsigned long long *high)
{
  *q = (unsigned int)((opt_71_padded_size_b ? opt_71_padded_size_b : 15) + 100);
  if ( value & 31 )
    return 0;
  /* (n q mod 2^32) / 100 in [value - 39, value - 8] */
  *low = value >= 39 ? 100ull * (value - 39) : 0, *high = 100ull * ((unsigned long long)value - 8) + 99;
  if ( value < 8 )
    return 0;
  if ( *high > 0xffffffffull )
    *high = 0xffffffffull;
  return *low <= *high;
}

int inv_padded_size_b_member(unsigned int n, unsigned int q, unsigned long long low, unsigned long long high)
{
  unsigned int product = n * q;
  return product >= low && product <= high;
}
