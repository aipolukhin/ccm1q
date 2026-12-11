/* Inverse of clear_float_constants (00441450), from its code: the float constant lists (the
   4-byte DAT_004b85d0, the other DAT_004b85d4) emptied; the value 0.  So the lists before
   are lost (any); now none and the value 0 (inv_clear_float_constants_holds: 1 when so, 0
   not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int float_constants_4_clear __asm__("DAT_004b85d0");
extern int float_constants_8_clear __asm__("DAT_004b85d4");
int inv_clear_float_constants_holds(int value)
{
  return !float_constants_4_clear && !float_constants_8_clear && !value;
}
