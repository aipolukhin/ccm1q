/* 00478270 init_unit_modes (READ: the unit mode DAT_004b9910 (2 under opt_2c, else 1) and the current mode the same, the pending flag cleared) */
#include "ccm1q_raw.h"
extern char unit_mode __asm__("DAT_004b9910");
extern char opt_2c __asm__("DAT_004be66c");
extern char current_mode __asm__("DAT_004b9911");
extern char pending_mode_flag __asm__("DAT_004b9912");
char init_unit_modes() __asm__("FUN_00478270");

char init_unit_modes()
{
  if ( opt_2c )
    unit_mode = 2;
  else
    unit_mode = 1;
  current_mode = unit_mode;
  pending_mode_flag = 0;
  return unit_mode;
}
