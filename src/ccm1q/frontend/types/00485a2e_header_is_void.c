/* 00485a2e header_is_void (INFERRED: kind 1 without derivations; make_conditional/make_assignment/crunch skip operands of that kind (void)) */
#include "ccm1q_raw.h"
BOOL __cdecl header_is_void(_BYTE *header_bytes) __asm__("FUN_00485a2e");

BOOL __cdecl header_is_void(_BYTE *header_bytes)
{
  return !header_bytes[1] && (*header_bytes & 0xF) == 1;
}
