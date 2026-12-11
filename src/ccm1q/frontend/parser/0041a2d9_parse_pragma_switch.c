/* 0041a2d9 parse_pragma_switch (READ: #pragma switch(ALL|NEXT, FREQ|NOFREQ|force_<strategy>) (the pragma table 004a3a60): "(" (expect_pragma_open); an identifier copied (copy_token_text, 256), ",", another identifier copied, both applied (apply_switch_pragma); a missing identifier or a rejected pair the message "invalid #pragma argument", a missing comma another message (trap stubs); then the close (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl copy_token_text(_DWORD *, _BYTE *, int) __asm__("FUN_00481b31");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern _DWORD __cdecl apply_switch_pragma(_BYTE *, _BYTE *) __asm__("FUN_004782ae");
extern char str_invalid_pragma_delimeter[] __asm__("s_invalid_#pragma_delimeter_004a2a70");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_switch() __asm__("FUN_0041a2d9");

__int16 parse_pragma_switch()
{
  _BYTE scope_word[256]; // [esp+Ch] [ebp-23Ch] BYREF
  int token_code; // [esp+10Ch] [ebp-13Ch]
  _DWORD token[14]; // [esp+110h] [ebp-138h] BYREF
  _BYTE setting_word[256]; // [esp+148h] [ebp-100h] BYREF

  LOWORD(token_code) = expect_pragma_open();
  if ( (_WORD)token_code )
    return token_code;
  LOWORD(token_code) = ccm_scan_token(token, 2);
  if ( (unsigned __int16)token_code == 57 )
  {
    copy_token_text(token, scope_word, 256);
    LOWORD(token_code) = ccm_scan_token(token, 2);
    if ( (unsigned __int16)token_code == 44 )
    {
      LOWORD(token_code) = ccm_scan_token(token, 2);
      if ( (unsigned __int16)token_code == 57 )
      {
        copy_token_text(token, setting_word, 256);
        if ( !apply_switch_pragma(scope_word, setting_word) )
          ccm_raw_template_message(str_invalid_pragma_argument);
      }
      else
      {
        ccm_raw_template_message(str_invalid_pragma_argument);
      }
    }
    else
    {
      ccm_raw_template_message(str_invalid_pragma_delimeter);
    }
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
