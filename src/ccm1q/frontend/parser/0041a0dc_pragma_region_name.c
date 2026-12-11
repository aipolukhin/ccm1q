/* 0041a0dc pragma_region_name (READ: #pragma region: "(", a string token (58, not wide) copied (copy_string_token, 256) names the region (set_region_name 0), set_mode, ")"; flush_unit_block first ('"pragma region" not allowed inside' a function), else 'invalid #pragma argument') */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern __int16 expect_pragma_open() __asm__("FUN_00419d7f");
extern _DWORD __cdecl ccm_scan_token(char *, int) __asm__("FUN_0046c252");
extern char *__cdecl set_region_name(int a1, char *Str) __asm__("FUN_00417d8a");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern int set_mode(void) __asm__("FUN_00454736");
extern __int16 expect_pragma_close() __asm__("FUN_00419dce");
extern char str_invalid_pragma_argument[] __asm__("s_invalid_#pragma_argument_004a2a50");
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");
extern char str_pragma_region_not_allowed_insi[] __asm__("s_\"pragma_region\"_not_allowed_insi_004a2ac8");
extern int flush_unit_block(void) __asm__("FUN_004478b0");
__int16 pragma_region_name() __asm__("FUN_0041a0dc");

__int16 pragma_region_name()
{
  __int16 open_code; // [esp+Ch] [ebp-140h]
  __int16 argument_code; // [esp+Ch] [ebp-140h]
  char argument[56]; // [esp+10h] [ebp-13Ch] BYREF
  char region_name[256]; // [esp+48h] [ebp-104h] BYREF
  char *complaint; // [esp+148h] [ebp-4h]

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(argument, 2);
  if ( flush_unit_block() )
  {
    if ( argument_code == 58 && argument[16] != 76 && copy_string_token((SdsScannedTokenText *)argument, region_name, 256) )
    {
      complaint = set_region_name(0, region_name);
      if ( complaint )
        ccm_raw_template_message(complaint);
      set_mode();
      return expect_pragma_close();
    }
    else
    {
      ccm_raw_template_message(str_invalid_pragma_argument);
      return argument_code;
    }
  }
  else
  {
    ccm_raw_template_message(str_pragma_region_not_allowed_insi);
    return argument_code;
  }
}
