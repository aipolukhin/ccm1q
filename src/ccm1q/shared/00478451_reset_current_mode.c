/* 00478451 reset_current_mode (READ: the current mode DAT_004b9911 given and set back to the unit's mode DAT_004b9910 (00478270: 2 under opt_2c, else 1)) */
#include "ccm1q_raw.h"
extern char current_mode __asm__("DAT_004b9911");
extern char unit_mode __asm__("DAT_004b9910");
int reset_current_mode() __asm__("FUN_00478451");

int reset_current_mode()
{
  int mode; // [esp+Ch] [ebp-4h]

  mode = current_mode;
  current_mode = unit_mode;
  return mode;
}
