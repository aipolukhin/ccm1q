/* 00468b8e parse_parameter_declarations (READ: the old-style parameter declarations before a function body (parse_type_specifiers, adjust_parameter_type, the class and redefinition messages)) */
#include "ccm1q_raw.h"
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _BYTE *) __asm__("FUN_00488640");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl parse_declared_type(_DWORD *, int, int) __asm__("FUN_00437ce9");
extern int __cdecl adjust_parameter_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00468a95");
extern char str_invalid_class_for_parameter[] __asm__("s_invalid_class_for_parameter_004ac770");
extern int __cdecl class_register_free(_BYTE *) __asm__("FUN_004341cc");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char listing_open __asm__("DAT_004a26b0");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern char str_parameter_omitted[] __asm__("s_parameter_omitted_'%s'_004ac80c");
extern int next_token() __asm__("FUN_0041a750");
extern int unget_token() __asm__("FUN_0041a869");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int __cdecl expect_token(int a1) __asm__("FUN_0045519a");
int parse_parameter_declarations() __asm__("FUN_00468b8e");

int parse_parameter_declarations()
{
  int result; // eax
  SdsTypeHeaderCandidate specifier_type; // [esp+14h] [ebp-24h] BYREF
  char storage_class[4]; // [esp+1Ch] [ebp-1Ch] BYREF
  _BYTE inline_flag[4]; // [esp+20h] [ebp-18h] BYREF
  SdsTypeHeaderCandidate parameter_type; // [esp+24h] [ebp-14h] BYREF
  int defines_type; // [esp+2Ch] [ebp-Ch]
  int symbol; // [esp+30h] [ebp-8h]
  int found_symbol; // [esp+34h] [ebp-4h]

  while ( 1 )
  {
    defines_type = parse_type_specifiers(&specifier_type, storage_class, inline_flag, nullptr);
    result = specifier_type.kind_qualifiers;
    if ( !specifier_type.kind_qualifiers )
    {
      result = storage_class[0];
      if ( !storage_class[0] )
      {
        result = inline_flag[0];
        if ( !inline_flag[0] )
          break;
      }
    }
    if ( opt_50_dialect && defines_type )
      ccm_raw_template_message(str_type_definition_not_allowed_in_t);
    if ( inline_flag[0] && !storage_class[0] )
      storage_class[0] = 89;
    if ( !specifier_type.kind_qualifiers )
    {
      specifier_type.kind_qualifiers = 4;
      specifier_type.derivation_count = 0;
    }
    if ( peek_token() != 32 )
    {
      do
      {
        parse_declared_type(&specifier_type, (int)&parameter_type, 1);
        adjust_parameter_type(&parameter_type);
        if ( storage_class[0] && storage_class[0] != 84 )
          ccm_raw_template_message(str_invalid_class_for_parameter);
        if ( storage_class[0] && class_register_free(&parameter_type) == -1 )
          storage_class[0] = 0;
        found_symbol = ccm_find_internal_symbol(4);
        if ( found_symbol )
        {
          if ( listing_open )
            listing_note_label(&identifier_text, 1);
          symbol = found_symbol;
          if ( *(_BYTE *)(found_symbol + 24) )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          copy_words8((_DWORD *)(symbol + 24), &parameter_type);
          if ( storage_class[0] == 84 )
            *(_DWORD *)(symbol + 8) |= 0x800u;
          *(_BYTE *)(symbol + 20) = 96;
        }
        else
        {
          report_error_with_text(str_parameter_omitted, (int)&identifier_text);
        }
      }
      while ( next_token() == 44 );
      unget_token();
    }
    expect_token(32);
  }
  return result;
}
