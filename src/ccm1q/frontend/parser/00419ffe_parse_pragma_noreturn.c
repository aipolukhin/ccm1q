/* 00419ffe parse_pragma_noreturn (READ: #pragma noreturn(f, g, ...) (the pragma table 004a3a60): "(" (expect_pragma_open), then identifiers (token 57, ccm_scan_token mode 2) each copied (copy_token_text, 256) and added to the named list (add_name_to_list) while "," follows; the token after given back (push_back_token), ")" and the line end (expect_pragma_close). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern __int16 __cdecl ccm_scan_token(_DWORD *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl copy_token_text(_DWORD *, char *, int) __asm__("FUN_00481b31");
extern int __cdecl add_name_to_list(char *Source) __asm__("FUN_004547dd");
extern _DWORD __cdecl push_back_token(_DWORD *) __asm__("FUN_0046b330");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
__int16 parse_pragma_noreturn() __asm__("FUN_00419ffe");

__int16 parse_pragma_noreturn()
{
  __int16 status; // [esp+Ch] [ebp-13Ch]
  _DWORD token[14]; // [esp+10h] [ebp-138h] BYREF
  char name[256]; // [esp+48h] [ebp-100h] BYREF

  status = expect_pragma_open();
  if ( status )
    return status;
  do
  {
    if ( ccm_scan_token(token, 2) != 57 )
      break;
    copy_token_text(token, name, 256);
    add_name_to_list(name);
  }
  while ( ccm_scan_token(token, 2) == 44 );
  push_back_token(token);
  return expect_pragma_close();
}
