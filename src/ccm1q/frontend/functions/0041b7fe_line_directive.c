/* 0041b7fe line_directive (READ: #line: a number (token_decimal_value) as the line (set_source_line), an optional string literal as the file name (DAT_004a3238 or DAT_004a2e30 by DAT_004bdcb5; DAT_004a2e18 set), then the line end; else the message and the rest of the line) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern _DWORD __cdecl ccm_scan_token(_BYTE *, int) __asm__("FUN_0046c252");
extern _DWORD __cdecl token_decimal_value(_BYTE *, int) __asm__("FUN_00481a0b");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_filename_too_long[] __asm__("s_filename_too_long_004a3f34");
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity) __asm__("FUN_00481890");
extern char str_invalid_line_directive[] __asm__("s_Invalid_#line_directive_004a3f48");
extern int __cdecl set_source_line(int a1) __asm__("FUN_004197c1");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char presumed_file_name __asm__("DAT_004a2e30");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern char names_to_save __asm__("DAT_004a2e18");
char *line_directive() __asm__("FUN_0041b7fe");

char *line_directive()
{
  char *result; // eax
  _BYTE file_name[1028]; // [esp+Ch] [ebp-448h] BYREF
  int line_code; // [esp+410h] [ebp-44h]
  _BYTE line_token[56]; // [esp+414h] [ebp-40h] BYREF
  char *name_copied; // [esp+44Ch] [ebp-8h]
  int line_number; // [esp+450h] [ebp-4h]

  name_copied = nullptr;
  LOWORD(line_code) = ccm_scan_token(line_token, 2);
  if ( (unsigned __int16)line_code != 60 )
    goto LABEL_12;
  line_number = token_decimal_value(line_token, 0xFFFFFFF);
  if ( !line_number )
    goto LABEL_12;
  LOWORD(line_code) = ccm_scan_token(line_token, 2);
  if ( (unsigned __int16)line_code != 55 )
  {
    if ( (unsigned __int16)line_code != 58 || line_token[16] != 34 )
      goto LABEL_12;
    if ( !copy_string_token((SdsScannedTokenText *)line_token, (char *)file_name, 1026) )
    {
      ccm_raw_template_message(str_filename_too_long);
      goto LABEL_13;
    }
    name_copied = file_name;
    LOWORD(line_code) = ccm_scan_token(line_token, 2);
    if ( (unsigned __int16)line_code != 55 )
    {
LABEL_12:
      ccm_raw_template_message(str_invalid_line_directive);
LABEL_13:
      while ( 1 )
      {
        result = (char *)(unsigned __int16)line_code;
        if ( (unsigned __int16)line_code == 55 )
          break;
        LOWORD(line_code) = ccm_scan_token(line_token, 2);
      }
      return result;
    }
  }
  result = (char *)set_source_line(line_number);
  if ( name_copied )
  {
    result = lib_strcpy(&source_file_name[(&presumed_file_name - source_file_name) & ((presumed_name_known != 0) - 1)], name_copied);
    names_to_save = 1;
  }
  return result;
}
