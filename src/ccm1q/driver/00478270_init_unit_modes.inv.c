/* Inverse of init_unit_modes (00478270), from its code: the unit mode DAT_004b9910 2 under
   opt_2c (DAT_004be66c) else 1, the current mode DAT_004b9911 the same, the pending flag
   DAT_004b9912 cleared; the value the unit mode.  So those before are lost (any); now so
   (inv_init_unit_modes_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern signed char unit_mode_init __asm__("DAT_004b9910");
extern signed char current_mode_init __asm__("DAT_004b9911");
extern signed char pending_mode_flag_init __asm__("DAT_004b9912");
extern char opt_2c_init __asm__("DAT_004be66c");
int inv_init_unit_modes_holds(int value)
{
  int mode = opt_2c_init ? 2 : 1;
  return unit_mode_init == mode && current_mode_init == mode && !pending_mode_flag_init && (signed char)value == mode;
}
