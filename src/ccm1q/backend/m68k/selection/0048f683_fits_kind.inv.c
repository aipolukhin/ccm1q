/* Inverse of fits_kind (0048f683), from its code: kind 0 fits_unsigned, 1 fits_signed,
   else constant_fits_width.  So by their inverses: for kind 0 the bits the numbers giving
   1 lie in (*mask, the interval unused), else the interval [*low, *high] of 1 (fits_signed
   also 0 always). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_fits_kind(int width, int kind, unsigned int *mask, int *low, int *high)
{
  if ( !kind )
    return *mask = inv_fits_unsigned(width), 0;
  if ( kind == 1 )
    return inv_fits_signed(width, low, high), 1;
  return inv_constant_fits_width(width, low, high), 2;
}
