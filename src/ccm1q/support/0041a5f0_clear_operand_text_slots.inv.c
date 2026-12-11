/* Inverse of clear_operand_text_slots (0041a5f0), from its code: the first byte of each of
   the 10 saved operand texts (50 bytes apart from DAT_004b71d8) set to 0; the value the
   last.  So those bytes before are lost (any); now 0 and the value the last slot
   (inv_clear_operand_text_slots_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern unsigned char operand_text_slots_clear[500] __asm__("DAT_004b71d8");
int inv_clear_operand_text_slots_holds(const unsigned char *value)
{
  int k;
  for ( k = 0; k < 10; ++k )
    if ( operand_text_slots_clear[50 * k] )
      return 0;
  return value == operand_text_slots_clear + 450;
}
