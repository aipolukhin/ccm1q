/* 00419f26 pragma_minalign (READ: the #pragma minalign handler (ccm_process_pragma's table, "minalign"): "(" expected (expect_pragma_open); ")" pushed back and the default floor (set_alignment_floor 0); a one-character number 1, 2 or 4 that floor; another "invalid #pragma argument" (ccm_raw_template_message); then the close (expect_pragma_close) its value. Category b before by its message string. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern int __cdecl push_back_token(const void *) __asm__("FUN_0046b330");
extern void __cdecl set_alignment_floor(int requested_alignment) __asm__("FUN_00454772");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 pragma_minalign() __asm__("FUN_00419f26");

__int16 pragma_minalign()
{
  __int16 token_code; // ax
  __int16 open_code; // [esp+10h] [ebp-3Ch]
  _DWORD token[14]; // [esp+14h] [ebp-38h] BYREF

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  token_code = ccm_scan_token(token, 2);
  if ( token_code == 14 )
  {
    push_back_token(token);
    set_alignment_floor(0);
  }
  else if ( token_code == 60 && !BYTE1(token[4]) && (SLOBYTE(token[4]) == 49 || SLOBYTE(token[4]) == 50 || SLOBYTE(token[4]) == 52) )
  {
    set_alignment_floor(SLOBYTE(token[4]) - 48);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
