/* 00463880 cxx_parse_operator_name (READ: IDA. Reads an overloaded operator token or conversion type and publishes the synthesized identifier.) */
#include "ccm1q_raw.h"
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _BYTE *) __asm__("FUN_00488640");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_storage_class_invalid_in_type_na[] __asm__("s_storage_class_invalid_in_type_na_004a65f0");
extern int __cdecl parse_declared_type(_DWORD *, int, int) __asm__("FUN_00437ce9");
extern char str_conversion_operator_cannot_retur[] __asm__("s_conversion_operator_cannot_retur_004a88d8");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern void __cdecl cxx_spell_operator_name(int, const SdsTypeHeaderCandidate *) __asm__("FUN_00465aac");
extern char str_invalid_operator_function_type[] __asm__("s_invalid_operator_function_type_004a8890");
void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00463880");

void __cdecl cxx_parse_operator_name(int *operator_token_out, SdsTypeHeaderCandidate *type_header)
{
  _BYTE secondary_specifier[4];
  int operator_token;
  SdsTypeHeaderCandidate parsed_type;
  _BYTE storage_specifier[4];

  operator_token = next_token();
  switch ( operator_token )
  {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 31:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 41:
    case 44:
    case 49:
    case 50:
    case 52:
    case 114:
    case 117:
      goto publish_operator;
    case 13:
      if ( next_token() != 14 )
        goto invalid_operator;
      goto publish_operator;
    case 15:
      if ( next_token() == 16 )
        goto publish_operator;
      goto invalid_operator;
    case 53:
    case 57:
    case 69:
    case 70:
    case 74:
    case 78:
    case 82:
    case 83:
    case 86:
    case 87:
    case 94:
    case 95:
    case 96:
      unget_token();
      parse_type_specifiers(&parsed_type, storage_specifier, secondary_specifier, nullptr);
      if ( storage_specifier[0] || secondary_specifier[0] )
        ccm_raw_template_message(str_storage_class_invalid_in_type_na);
      parse_declared_type(&parsed_type, (int)type_header, 8);
      if ( header_is_function(type_header) )
        ccm_raw_template_message(str_conversion_operator_cannot_retur);
      operator_token = 0;
publish_operator:
      *operator_token_out = operator_token;
      cxx_spell_operator_name(operator_token, type_header);
      break;
    default:
invalid_operator:
      unget_token();
      ccm_raw_template_message(str_invalid_operator_function_type);
      break;
  }
}
