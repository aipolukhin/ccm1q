/* Inverse of trailing_zeros (00478e1b), from its code: the zero bits below the lowest set
   one (0 for 0).  So a count v gives the words with bit v set and the bits below clear
   (*care, *bits), and for 0 also the word 0 (*zero_too).  1, 0 for a count of 32 or more. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_trailing_zeros(int value, unsigned int *care, unsigned int *bits, int *zero_too)
{
  if ( value < 0 || value > 31 )
    return 0;
  *care = value == 31 ? 0xffffffffu : (2u << value) - 1, *bits = 1u << value, *zero_too = !value;
  return 1;
}
