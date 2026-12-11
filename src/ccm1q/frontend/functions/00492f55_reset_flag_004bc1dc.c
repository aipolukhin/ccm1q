/* 00492f55 reset_flag_004bc1dc (READ: the byte DAT_004bc1dc set 0) */
#include "ccm1q_raw.h"
extern char string_char_state __asm__("DAT_004bc1dc");
void reset_flag_004bc1dc() __asm__("FUN_00492f55");

void reset_flag_004bc1dc()
{
  string_char_state = 0;
}
