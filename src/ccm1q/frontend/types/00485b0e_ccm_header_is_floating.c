/* 00485b0e. Test for an underived float, double or long double. */
#include "ccm1q_raw.h"
BOOL __cdecl ccm_header_is_floating(_BYTE *header_bytes) __asm__("FUN_00485b0e");

BOOL __cdecl ccm_header_is_floating(_BYTE *header_bytes)
{
  int kind; // [esp+Ch] [ebp-4h]

  if ( header_bytes[1] )
    return 0;
  kind = *header_bytes & 0xF;
  return kind == 6 || kind == 7 || kind == 8;
}
