/* 004683b0 parse_parameter_list (READ: a function declarator's parameter list into a function descriptor (prototype or identifier list)) */
#include "ccm1q_raw.h"
extern char in_parameter_list __asm__("DAT_004bd24c");
extern int *__cdecl ccm_create_internal_symbol(int *a1, char *Source, char a3, int a4) __asm__("FUN_004291f5");
extern int stack_top_mode() __asm__("FUN_004549f5");
extern char str_this[] __asm__("DAT_004ac7e4");
extern int __cdecl make_tagged_type(int a1, int a2) __asm__("FUN_0045528d");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern char str_dtor[] __asm__("s_:dtor_004a3fc0");
extern char str_ctor[] __asm__("s_:ctor_004a3fb8");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern _DWORD __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *record) __asm__("FUN_0042fd14");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern int __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _BYTE *) __asm__("FUN_00488640");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl parse_parameter_type(_DWORD *, int, int) __asm__("FUN_00468a51");
extern int peek_token() __asm__("FUN_0041a8b7");
extern int __cdecl adjust_parameter_type(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00468a95");
extern char str_invalid_class_for_parameter[] __asm__("s_invalid_class_for_parameter_004ac770");
extern int __cdecl class_register_free(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004341cc");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_identifier_redefined[] __asm__("s_identifier_'%s'_redefined_004a5b28");
extern char str_identifier_cannot_have_q[] __asm__("s_identifier_'%s'_cannot_have_::_q_004ac790");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int __cdecl listing_note_label(char *Buffer, int) __asm__("FUN_004199b0");
extern char listing_open __asm__("DAT_004a26b0");
extern int default_argument_count __asm__("DAT_004bd248");
extern void __cdecl cxx_defer_default_argument(void) __asm__("FUN_0042b570");
extern int __cdecl cxx_parse_default_argument(SdsNominalRecordCandidate *, int) __asm__("FUN_0042b67a");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int unget_token() __asm__("FUN_0041a869");
extern char str_missing_type_on_prototype_parame[] __asm__("s_missing_type_on_prototype_parame_004ac7c0");
extern BOOL __cdecl header_is_void(_BYTE *) __asm__("FUN_00485a2e");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern char str_missing_parameter_after_comma[] __asm__("s_missing_parameter_after_comma_004ac7ec");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern _DWORD __cdecl parameter_bytes(SdsFunctionDescriptorCandidate *) __asm__("FUN_00488125");
SdsFunctionDescriptorCandidate *__cdecl parse_parameter_list(char *diagnostic_context, SdsNominalRecordCandidate *member_class) __asm__("FUN_004683b0");

SdsFunctionDescriptorCandidate *__cdecl parse_parameter_list(char *diagnostic_context, SdsNominalRecordCandidate *member_class)
{
  int argument_count; // eax
  int parameter_symbol; // [esp+14h] [ebp-38h] BYREF
  SdsTypeHeaderCandidate specifier_type; // [esp+18h] [ebp-34h] BYREF
  int separator; // [esp+20h] [ebp-2Ch]
  char storage_class[4]; // [esp+24h] [ebp-28h] BYREF
  _BYTE inline_flag[4]; // [esp+28h] [ebp-24h] BYREF
  int parameter_position; // [esp+2Ch] [ebp-20h]
  char saved_in_parameter_list; // [esp+30h] [ebp-1Ch]
  int variadic; // [esp+34h] [ebp-18h]
  int scratch_symbol; // [esp+38h] [ebp-14h] BYREF
  SdsTypeHeaderCandidate parameter_type; // [esp+3Ch] [ebp-10h] BYREF
  SdsFunctionDescriptorCandidate *descriptor; // [esp+44h] [ebp-8h] BYREF
  int end_symbol; // [esp+48h] [ebp-4h] BYREF

  saved_in_parameter_list = in_parameter_list;
  in_parameter_list = 1;
  variadic = 0;
  parameter_position = 1;
  ccm_create_internal_symbol((int *)&descriptor, nullptr, 114, 0);
  if ( stack_top_mode() )
    descriptor->flags_and_argument_count_04 = 2;
  else
    descriptor->flags_and_argument_count_04 = 0;
  if ( member_class )
  {
    ccm_create_internal_symbol(&scratch_symbol, str_this, 96, 0);
    *(_DWORD *)(scratch_symbol + 8) |= 0x200u;
    make_tagged_type((int)&parameter_type, (int)member_class);
    parameter_type.derivation_count = 1;
    parameter_type.derivation_index = -5;
    copy_words8((_DWORD *)(scratch_symbol + 24), &parameter_type);
    if ( !lib_strcmp(&identifier_text, member_class->name_prefix_30) && (cxx_lookup_pending || cxx_has_virtual_base(member_class)) )
    {
      ccm_create_internal_symbol(&scratch_symbol, &str_dtor[(str_ctor - str_dtor) & ((cxx_lookup_pending != 0) - 1)], 96, 0);
      *(_DWORD *)(scratch_symbol + 8) |= 0x200u;
      parameter_type.kind_qualifiers = 4;
      parameter_type.derivation_count = 0;
      copy_words8((_DWORD *)(scratch_symbol + 24), &parameter_type);
    }
  }
  if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, nullptr) && opt_50_dialect )
    ccm_raw_template_message(str_type_definition_not_allowed_in_t);
  if ( inline_flag[0] && !storage_class[0] )
    storage_class[0] = 89;
  if ( specifier_type.kind_qualifiers || storage_class[0] || opt_50_dialect && peek_token() == 30 )
  {
    descriptor->flags_and_argument_count_04 |= 1u;
    if ( opt_50_dialect && !specifier_type.kind_qualifiers && peek_token() == 30 )
    {
      next_token();
      parameter_type.kind_qualifiers = 1;
      parameter_type.derivation_count = 0;
      variadic = 1;
    }
    else
    {
      if ( !specifier_type.kind_qualifiers )
      {
        specifier_type.kind_qualifiers = 4;
        specifier_type.derivation_count = 0;
      }
      parse_parameter_type(&specifier_type, (int)&parameter_type, 0);
    }
    if ( !header_is_void(&parameter_type) )
    {
      while ( 1 )
      {
        adjust_parameter_type(&parameter_type);
        if ( storage_class[0] && storage_class[0] != 84 && (!opt_50_dialect || storage_class[0] != 66) )
          ccm_raw_template_message(str_invalid_class_for_parameter);
        if ( storage_class[0] == 84 && class_register_free(&parameter_type) == -1 )
          storage_class[0] = 0;
        if ( identifier_text )
        {
          scratch_symbol = ccm_find_internal_symbol(4);
          if ( scratch_symbol )
            report_error_with_text(str_identifier_redefined, (int)&identifier_text);
          if ( opt_50_dialect && cxx_explicit_scope )
            report_error_with_text(str_identifier_cannot_have_q, (int)&identifier_text);
          if ( listing_open )
            listing_note_label(&identifier_text, 0);
        }
        ccm_create_internal_symbol(&parameter_symbol, &identifier_text, 96, 1);
        *(_DWORD *)(parameter_symbol + 8) |= (storage_class[0] == 84 ? 0x800 : 0) | 0x200;
        copy_words8((_DWORD *)(parameter_symbol + 24), &parameter_type);
        if ( opt_50_dialect && peek_token() == 11 )
        {
          *(_DWORD *)(parameter_symbol + 8) |= 0x4000u;
          *(_WORD *)(parameter_symbol + 18) = default_argument_count++;
          next_token();
          if ( nominal_record_unflagged() )
            cxx_defer_default_argument();
          else
            cxx_parse_default_argument((SdsNominalRecordCandidate *)parameter_symbol, parameter_position);
        }
        ++parameter_position;
        separator = next_token();
        if ( separator != 44 )
        {
          unget_token();
          if ( !opt_50_dialect || separator != 30 )
            break;
        }
        if ( next_token() == 30 )
        {
          variadic = 1;
          break;
        }
        unget_token();
        if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, nullptr) && opt_50_dialect )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( inline_flag[0] && !storage_class[0] )
          storage_class[0] = 89;
        if ( !specifier_type.kind_qualifiers && !storage_class[0] )
        {
          ccm_raw_template_message(str_missing_type_on_prototype_parame);
          break;
        }
        if ( !specifier_type.kind_qualifiers )
        {
          specifier_type.kind_qualifiers = 4;
          specifier_type.derivation_count = 0;
        }
        parse_parameter_type(&specifier_type, (int)&parameter_type, 0);
      }
    }
  }
  else
  {
    separator = 1;
    if ( !identifier_pending )
      goto LABEL_21;
    identifier_pending = 0;
    while ( 1 )
    {
      scratch_symbol = ccm_find_internal_symbol(4);
      if ( scratch_symbol )
        report_error_with_text(str_identifier_redefined, (int)&identifier_text);
      if ( listing_open )
        listing_note_label(&identifier_text, 0);
      ccm_create_internal_symbol(&scratch_symbol, &identifier_text, 96, 1);
      *(_DWORD *)(scratch_symbol + 8) |= 0x200u;
      if ( next_token() != 44 )
        break;
      separator = 0;
LABEL_21:
      if ( next_token() != 57 )
        goto LABEL_30;
      copy_token_name();
    }
    separator = 1;
LABEL_30:
    unget_token();
    if ( !separator )
      ccm_raw_template_message(str_missing_parameter_after_comma);
  }
  ccm_create_internal_symbol(&end_symbol, nullptr, 115, 0);
  if ( variadic )
  {
    *(_DWORD *)(end_symbol + 4) |= 1u;
    ccm_set_descriptor_count(descriptor, 0, diagnostic_context, 1);
  }
  if ( (descriptor->flags_and_argument_count_04 & 3) == 3 )
  {
    argument_count = parameter_bytes(descriptor);
    ccm_set_descriptor_count(descriptor, argument_count, diagnostic_context, 1);
  }
  in_parameter_list = saved_in_parameter_list;
  return descriptor;
}
