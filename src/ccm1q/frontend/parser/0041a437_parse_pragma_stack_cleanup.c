/* 0041a437 parse_pragma_stack_cleanup (READ: #pragma stack_cleanup(n) and stack_cleanup() (the pragma table 004a3a60): "(" (expect_pragma_open); a token (mode 2): ")" (14) given back (push_back_token) and the limit 0, a number (60) its decimal value (token_decimal_value, up to 0x7fffffff) the limit (set_stack_pop_drop_limit), another the message "invalid #pragma argument" (a trap stub); then the close (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl push_back_token(_DWORD *) __asm__("FUN_0046b330");
extern _DWORD __cdecl set_stack_pop_drop_limit(unsigned int) __asm__("FUN_00474900");
extern unsigned int __cdecl token_decimal_value(int, unsigned int) __asm__("FUN_00481a0b");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_stack_cleanup() __asm__("FUN_0041a437");

__int16 parse_pragma_stack_cleanup()
{
  __int16 token_code; // ax
  unsigned int limit; // [esp+Ch] [ebp-40h]
  __int16 status; // [esp+10h] [ebp-3Ch]
  _DWORD token[14]; // [esp+14h] [ebp-38h] BYREF

  status = expect_pragma_open();
  if ( status )
    return status;
  token_code = ccm_scan_token(token, 2);
  if ( token_code == 14 )
  {
    push_back_token(token);
    set_stack_pop_drop_limit(0);
  }
  else if ( token_code == 60 )
  {
    limit = token_decimal_value((int)token, 0x7FFFFFFFu);
    set_stack_pop_drop_limit(limit);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
