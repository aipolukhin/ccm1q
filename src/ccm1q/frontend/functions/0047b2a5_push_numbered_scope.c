/* 0047b2a5 push_numbered_scope (READ: push_scope_same of the next scope number (DAT_004b991c one more)) */
#include "ccm1q_raw.h"
extern int __cdecl push_scope_same(__int16 a1) __asm__("FUN_0047b240");
extern __int16 scope_number __asm__("DAT_004b991c");
int push_numbered_scope() __asm__("FUN_0047b2a5");

int push_numbered_scope()
{
  return push_scope_same(++scope_number);
}
