/* 0041a4ef parse_pragma_asm_symbols (READ: #pragma asm_symbols("...") and asm_symbols() (the pragma table 004a3a60): "(" (expect_pragma_open); a token (mode 2): ")" (14) given back (push_back_token) and the empty text set (the default delimiters), a string (58) decoded (copy_string_token, 256) and set (set_asm_symbol_delimiters), a rejected text or another token the message "invalid #pragma argument" (a trap stub); then the close (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl push_back_token(_DWORD *) __asm__("FUN_0046b330");
extern int __cdecl set_asm_symbol_delimiters(char *Str) __asm__("FUN_00454a0d");
extern char empty_pragma_text[4] __asm__("DAT_004a2af8");
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_asm_symbols() __asm__("FUN_0041a4ef");

__int16 parse_pragma_asm_symbols()
{
  __int16 token_code; // ax
  __int16 status; // [esp+Ch] [ebp-13Ch]
  _DWORD token[14]; // [esp+10h] [ebp-138h] BYREF
  char delimiters[256]; // [esp+48h] [ebp-100h] BYREF

  status = expect_pragma_open();
  if ( status )
    return status;
  token_code = ccm_scan_token(token, 2);
  if ( token_code == 14 )
  {
    push_back_token(token);
    set_asm_symbol_delimiters(empty_pragma_text);
  }
  else if ( token_code == 58 )
  {
    copy_string_token((SdsScannedTokenText *)token, (char *)delimiters, 256);
    if ( !set_asm_symbol_delimiters(delimiters) )
      ccm_raw_template_message(str_invalid_pragma_argument);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
