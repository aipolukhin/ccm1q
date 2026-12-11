/* 0047b2d8 push_new_scope (READ: push_scope_entry of the next scope number (DAT_004b991c one more) and the top entry's second halfword) */
#include "ccm1q_raw.h"
extern __int16 __cdecl push_scope_entry(__int16 a1, __int16 a2) __asm__("FUN_0047b25b");
extern __int16 scope_number __asm__("DAT_004b991c");
extern int scope_stack_top __asm__("DAT_004bcc24");
__int16 push_new_scope() __asm__("FUN_0047b2d8");

__int16 push_new_scope()
{
  return push_scope_entry(++scope_number, *(_WORD *)(scope_stack_top + 2));
}
