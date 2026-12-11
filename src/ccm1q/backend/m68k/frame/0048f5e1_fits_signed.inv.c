/* Inverse of fits_signed (0048f5e1), from its code: 1 for 0, for any number when the
   width is 32, else when -bits[width] <= number <= bits[width] - 1 (DAT_004b54c8:
   1 << (width - 1)).

   inv_fits_signed: the numbers it accepts at a width, as the interval [*low, *high]
   (0 always among them). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int signed_bits_fits[34] __asm__("DAT_004b54c8");

void inv_fits_signed(int width, int *low, int *high)
{
  if ( width == 32 )
    *low = (int)0x80000000u, *high = 0x7fffffff;
  else
    *low = -signed_bits_fits[width], *high = signed_bits_fits[width] - 1;
}
