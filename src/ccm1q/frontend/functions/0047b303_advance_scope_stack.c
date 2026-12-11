/* 0047b303 advance_scope_stack (READ: scope_stack_top advanced by 4 (as advance_counter)) */
#include "ccm1q_raw.h"
extern int scope_stack_top __asm__("DAT_004bcc24");
void advance_scope_stack() __asm__("FUN_0047b303");

void advance_scope_stack()
{
  scope_stack_top += 4;
}
