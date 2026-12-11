/* 00481f10 peep_reset (READ: window state 0, no dangling label) */
#include "ccm1q_raw.h"
extern char peep_label_dangling __asm__("DAT_004bc462");
extern int peep_window_state __asm__("DAT_004b9e98");
void peep_reset() __asm__("FUN_00481f10");

void peep_reset()
{
  peep_label_dangling = 0;
  peep_window_state = 0;
}
