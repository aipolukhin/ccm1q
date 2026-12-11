/* 00485acf header_is_bit_field (READ: kind 0xB without derivations) */
#include "ccm1q_raw.h"
BOOL __cdecl header_is_bit_field(_BYTE *header_bytes) __asm__("FUN_00485acf");

BOOL __cdecl header_is_bit_field(_BYTE *header_bytes)
{
  return !header_bytes[1] && (*header_bytes & 0xF) == 0xB;
}
