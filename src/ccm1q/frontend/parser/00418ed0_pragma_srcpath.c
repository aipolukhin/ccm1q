/* 00418ed0 pragma_srcpath (READ: #pragma srcpath: a string literal copied (copy_string_token) into DAT_004a3640, then the line end; else the message) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_pragma_srcpath[] __asm__("s_invalid_#pragma_srcpath_004a2968");
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");
extern char srcpath_directory __asm__("DAT_004a3640");
__int16 pragma_srcpath() __asm__("FUN_00418ed0");

__int16 pragma_srcpath()
{
  __int16 result; // ax
  __int16 path_code; // [esp+Ch] [ebp-3Ch]
  _BYTE path_token[56]; // [esp+10h] [ebp-38h] BYREF

  path_code = ccm_scan_token(path_token, 2);
  if ( path_code != 58
    || path_token[16] != 34
    || !copy_string_token((SdsScannedTokenText *)path_token, &srcpath_directory, 1026)
    || (result = ccm_scan_token(path_token, 2), path_code = result, result != 55) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcpath);
    return path_code;
  }
  return result;
}
