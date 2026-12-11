/* Inverse of exchange_unit_flag (00454799), from its code: the byte DAT_004b868c set to the
   argument (a byte), the value its old byte (signed).  So the byte before is the value
   (-128..127) and the byte now the argument (inv_exchange_unit_flag: 1 with *before the
   byte before, 0 when the value or the byte now cannot be the call's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char unit_flag_exchange __asm__("DAT_004b868c");
int inv_exchange_unit_flag(signed char argument, int value, signed char *before)
{
  if ( value < -128 || value > 127 || unit_flag_exchange != argument )
    return 0;
  *before = (signed char)value;
  return 1;
}
