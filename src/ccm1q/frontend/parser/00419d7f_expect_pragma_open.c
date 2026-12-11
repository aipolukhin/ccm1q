/* 00419d7f expect_pragma_open (READ: a token (mode 2) "(" gives 0, else the message missing parenthesis (a trap stub) and its code) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_missing_parenthesis[] __asm__("s_missing_parenthesis_004a2a18");
__int16 expect_pragma_open() __asm__("FUN_00419d7f");

__int16 expect_pragma_open()
{
  __int16 open_code; // [esp+Ch] [ebp-3Ch]
  _BYTE open_token[56]; // [esp+10h] [ebp-38h] BYREF

  open_code = ccm_scan_token(open_token, 2);
  if ( open_code == 13 )
    return 0;
  ccm_raw_template_message(str_missing_parenthesis);
  return open_code;
}
