/* 0047b240 push_scope_same (READ: push_scope_entry of the halfword twice) */
#include "ccm1q_raw.h"
extern short __cdecl push_scope_entry(short scope_number, short lookup_floor) __asm__("FUN_0047b25b");
int __cdecl push_scope_same(__int16 scope_number) __asm__("FUN_0047b240");

int __cdecl push_scope_same(__int16 scope_number)
{
  return push_scope_entry(scope_number, scope_number);
}
