/* 0047b504 reset_scope_stack (READ: the scope stack top DAT_004bcc24 set to its base DAT_004b9cc0, the scope number DAT_004b991c 0, a first scope pushed (push_scope_same 0)) */
#include "ccm1q_raw.h"
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int scope_stack_base __asm__("DAT_004b9cc0");
extern __int16 scope_number __asm__("DAT_004b991c");
extern int __cdecl push_scope_same(__int16 a1) __asm__("FUN_0047b240");
int reset_scope_stack() __asm__("FUN_0047b504");

int reset_scope_stack()
{
  scope_stack_top = (int)&scope_stack_base;
  scope_number = 0;
  return push_scope_same(0);
}
