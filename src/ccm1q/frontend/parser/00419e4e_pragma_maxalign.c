/* 00419e4e pragma_maxalign (READ: #pragma maxalign: "(", none (")": the token pushed back, the stack alignment) or 1, 2, 4 as the ceiling, ")" and the line end) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl push_back_token(_DWORD *) __asm__("FUN_0046b330");
extern void __cdecl set_alignment_ceiling(int requested_alignment) __asm__("FUN_0045474b");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 pragma_maxalign() __asm__("FUN_00419e4e");

__int16 pragma_maxalign()
{
  __int16 argument_code; // ax
  __int16 open_code; // [esp+10h] [ebp-3Ch]
  _DWORD argument[14]; // [esp+14h] [ebp-38h] BYREF

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(argument, 2);
  if ( argument_code == 14 )
  {
    push_back_token(argument);
    set_alignment_ceiling(0);
  }
  else if ( argument_code == 60 && !((char *)argument)[17] && (((char *)argument)[16] == 49 || ((char *)argument)[16] == 50 || ((char *)argument)[16] == 52) )
  {
    set_alignment_ceiling(((char *)argument)[16] - 48);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
