/* 00419dce expect_pragma_close (READ: a token ")" then the line end (55), else the messages (trap stubs); the last code) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_extra_tokens_on_pragma_line[] __asm__("s_extra_tokens_on_#pragma_line_004a2a30");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
__int16 expect_pragma_close() __asm__("FUN_00419dce");

__int16 expect_pragma_close()
{
  __int16 close_code; // [esp+Ch] [ebp-3Ch]
  __int16 end_code; // [esp+Ch] [ebp-3Ch]
  _BYTE close_token[56]; // [esp+10h] [ebp-38h] BYREF

  close_code = ccm_scan_token(close_token, 2);
  if ( close_code == 14 )
  {
    end_code = ccm_scan_token(close_token, 2);
    if ( end_code != 55 )
      ccm_raw_template_message(str_extra_tokens_on_pragma_line);
    return end_code;
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
    return close_code;
  }
}
