/* Inverse of constant_fits_width (0048f644), from its code: every number from width 31,
   else fits_signed one bit wider: the interval of inv_fits_signed(width + 1). */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_constant_fits_width(int width, int *low, int *high)
{
  if ( width >= 31 )
    *low = (int)0x80000000u, *high = 0x7fffffff;
  else
    inv_fits_signed(width + 1, low, high);
}
