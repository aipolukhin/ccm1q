/* 004549f5 stack_top_mode (READ: returns the +4 word of the list head DAT_004b8684 (004548ae sets it 2 under opt_3b, else 0)) */
#include "ccm1q_raw.h"
extern int mode_stack_top __asm__("DAT_004b8684");
int stack_top_mode() __asm__("FUN_004549f5");

int stack_top_mode()
{
  return *(_DWORD *)(mode_stack_top + 4);
}
