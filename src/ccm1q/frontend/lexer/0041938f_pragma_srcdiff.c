/* 0041938f pragma_srcdiff (READ: the #pragma srcdiff handler (ccm_process_pragma's table, "srcdiff"): a signed number (scan_signed_decimal) into listing_line_offset, then the line end (a token in mode 2, 55); otherwise "invalid #pragma srcdiff" (ccm_raw_template_message) and that token's code; the value the last code. Category b before by its message string. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 __cdecl scan_signed_decimal(unsigned int *) __asm__("FUN_004192ba");
extern int listing_line_offset __asm__("DAT_004a3a44");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_srcdiff[] __asm__("s_invalid_#pragma_srcdiff_004a2998");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
__int16 pragma_srcdiff() __asm__("FUN_0041938f");

__int16 pragma_srcdiff()
{
  __int16 end_code; // ax
  __int16 token_code; // [esp+Ch] [ebp-3Ch]
  _DWORD line_end_token[14]; // [esp+10h] [ebp-38h] BYREF

  token_code = scan_signed_decimal((unsigned int *)&listing_line_offset);
  if ( token_code != 60 || (end_code = ccm_scan_token(line_end_token, 2), token_code = end_code, end_code != 55) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcdiff);
    return token_code;
  }
  return end_code;
}
