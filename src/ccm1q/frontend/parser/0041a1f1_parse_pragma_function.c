/* 0041a1f1 parse_pragma_function (READ: #pragma function(called|calling) and #pragma function() (the pragma table 004a3a60): "(" (expect_pragma_open); an identifier (57) copied (copy_token_text, 256) and the next token scanned; the token given back (push_back_token); a name pushes its mode (push_stack_mode), none pops (pop_stack_mode); either failing the message "invalid #pragma argument"; then the close (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl copy_token_text(_DWORD *, _BYTE *, int) __asm__("FUN_00481b31");
extern _DWORD __cdecl push_back_token(_DWORD *) __asm__("FUN_0046b330");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern _DWORD __cdecl push_stack_mode(_BYTE *) __asm__("FUN_00454902");
extern int pop_stack_mode(void) __asm__("FUN_004549bf");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_function() __asm__("FUN_0041a1f1");

__int16 parse_pragma_function()
{
  _BYTE mode_name[256]; // [esp+Ch] [ebp-13Ch] BYREF
  int token_code; // [esp+10Ch] [ebp-3Ch]
  _DWORD token[14]; // [esp+110h] [ebp-38h] BYREF

  mode_name[0] = 0;
  LOWORD(token_code) = expect_pragma_open();
  if ( (_WORD)token_code )
    return token_code;
  LOWORD(token_code) = ccm_scan_token(token, 2);
  if ( (unsigned __int16)token_code == 57 )
  {
    copy_token_text(token, mode_name, 256);
    ccm_scan_token(token, 2);
  }
  push_back_token(token);
  if ( mode_name[0] )
  {
    if ( !push_stack_mode(mode_name) )
      ccm_raw_template_message(str_invalid_pragma_argument);
  }
  else if ( !pop_stack_mode() )
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
