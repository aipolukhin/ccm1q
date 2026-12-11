/* Inverse of clear_flag_40 (004145e0), from its code: the flags given without bit 0x40.  So
   a value with the bit has no preimage; one without has two: itself and itself with the
   bit (inv_clear_flag_40: their count, each in preimages[2]). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_clear_flag_40(unsigned int value, unsigned int *preimages)
{
  if ( value & 0x40 )
    return 0;
  preimages[0] = value, preimages[1] = value | 0x40;
  return 2;
}
