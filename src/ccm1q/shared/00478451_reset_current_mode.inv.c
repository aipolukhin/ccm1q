/* Inverse of reset_current_mode (00478451), from its code: the current mode DAT_004b9911 (a
   signed byte) given and set to the unit's mode DAT_004b9910.  So the current mode now is
   the unit's and the one before the value's byte (inv_reset_current_mode_holds: 1 when
   so, 0 not; the mode before (signed char)value). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char current_mode_reset __asm__("DAT_004b9911");
extern signed char unit_mode_reset __asm__("DAT_004b9910");
int inv_reset_current_mode_holds(int value)
{
  return current_mode_reset == unit_mode_reset && value == (signed char)value;
}
