/* Inverse of ascii_lower (004925d0), from its code: a value from 65 to 90 (A..Z) gets 32
   added, any other is returned as it is.  So a value's preimages are: 97..122 (a..z)
   itself and the upper letter 32 below; 65..90 none (never a value); any other itself.
   inv_ascii_lower gives their count and the preimages (at most two). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ascii_lower(int value, int preimages[2])
{
  if ( value >= 65 && value <= 90 )
    return 0;
  preimages[0] = value;
  if ( value >= 97 && value <= 122 )
    return preimages[1] = value - 32, 2;
  return 1;
}
