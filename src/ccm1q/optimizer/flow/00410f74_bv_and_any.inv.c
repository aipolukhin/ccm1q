/* Inverse of bv_and_any (00410f74), from its code: bv_and, the value 1 when a word is
   left nonzero.  So the value is the after's having a bit (inv_bv_and_any_holds) and the
   destination before bv_and's family (inv_bv_and_member). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_bv_and_any_holds(const unsigned int *destination, int value)
{
  unsigned int k;
  int any = 0;
  for ( ; destination; destination = (const unsigned int *)destination[0] )
    for ( k = 0; k < destination[1]; ++k )
      any |= destination[2 + k] != 0;
  return any == value;
}
