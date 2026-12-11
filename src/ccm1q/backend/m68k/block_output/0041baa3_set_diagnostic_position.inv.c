/* Inverse of set_diagnostic_position (0041baa3), from its code: the argument, or the saved
   position for 0, becomes the position (the alternate one under DAT_004be4d2) and the
   value.  So the value gives the argument: it, or also 0 when it is the saved one
   (*zero_too); the position before any.  1, or 0 when the position is not the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int diagnostic_position_alternate_set __asm__("DAT_004bdcb0");
extern int saved_diagnostic_position_set __asm__("DAT_004b73e0");
extern int diagnostic_position_set __asm__("DAT_004bdcac");
extern char alternate_positions_set __asm__("DAT_004be4d2");

int inv_set_diagnostic_position(int value, int *zero_too)
{
  *zero_too = value == saved_diagnostic_position_set;
  return (alternate_positions_set ? diagnostic_position_alternate_set : diagnostic_position_set) == value && (value || *zero_too);
}
