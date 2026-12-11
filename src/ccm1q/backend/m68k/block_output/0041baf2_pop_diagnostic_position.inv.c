/* Inverse of pop_diagnostic_position (0041baf2), from its code: the position (the
   alternate one under DAT_004be4d2) becomes the saved one, which is the value.  So the
   state after has the position equal to the saved one and the value; the position before
   any (1), else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int diagnostic_position_alternate_pop __asm__("DAT_004bdcb0");
extern int saved_diagnostic_position_pop __asm__("DAT_004b73e0");
extern int diagnostic_position_pop __asm__("DAT_004bdcac");
extern char alternate_positions_pop __asm__("DAT_004be4d2");

int inv_pop_diagnostic_position(int value)
{
  return value == saved_diagnostic_position_pop && (alternate_positions_pop ? diagnostic_position_alternate_pop : diagnostic_position_pop) == value;
}
