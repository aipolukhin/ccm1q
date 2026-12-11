/* 0042a436 cxx_member_definition (READ: IDA. Resolves an out-of-class member definition, adjusts special-member declarations and checks the declaration against the class member.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_constructor_destructor_cannot_ha[] __asm__("s_constructor/destructor_cannot_ha_004a5464");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int, int) __asm__("FUN_00487b7f");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern int __cdecl set_derivation_at(int, int, int, int) __asm__("FUN_0048587c");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern char str_constructor_destructor_must_be_f[] __asm__("s_constructor/destructor_must_be_f_004a543c");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char str_illegal_use_of_complement_operat[] __asm__("s_illegal_use_of_complement_operat_004a5494");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern SdsNominalRecordCandidate *__cdecl cxx_find_matching_member_function(SdsNominalRecordCandidate *lookup_class, SdsTypeHeaderCandidate *requested_type) __asm__("FUN_00430aa8");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char __cdecl cxx_prefix_scope_to_identifier(const SdsClassLookupState *scope) __asm__("FUN_0042f21e");
extern char str_conversion_function_cannot_have_a[] __asm__("s_conversion_function_cannot_have_a_004a5348");
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");
extern char str_operator_applies_only_to_funct[] __asm__("s_'operator'_applies_only_to_funct_004a5b90");
extern char str_conversion_function_cannot_have_r[] __asm__("s_conversion_function_cannot_have_r_004a5378");
extern int cxx_scope_qualifier __asm__("DAT_004bdbac");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeaderCandidate *type_header, int allocation_mode, void **diagnostic_context) __asm__("FUN_004345e8");
extern char ccm1q_ref_004a54d0[] __asm__("DAT_004a54d0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_unmarked_nonpure_virtual(SdsNominalRecordCandidate *class_record) __asm__("FUN_0048c8b7");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_deferred_definitions __asm__("DAT_004bc46c");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern BOOL __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *) __asm__("FUN_00485d3e");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_type_mismatch_on[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern BOOL __cdecl types_assignable(_DWORD *, _DWORD *, int) __asm__("FUN_004871ea");
extern char str_not_static_or_function_memb[] __asm__("s_'%s'_not_static_or_function_memb_004a54d8");
extern char str_invalid_storage_class_for_member_004a54fc[] __asm__("s_invalid_storage_class_for_member_004a54fc");
extern char str_static_members_can_be_defined_on[] __asm__("s_static_members_can_be_defined_on_004a5528");
extern char str_undefined_member[] __asm__("s_undefined_member_'%s'_004a54b8");
SdsNominalRecordCandidate *__cdecl cxx_member_definition(int scope_kind, int explicit_storage_class, int explicit_type_seen, SdsTypeHeaderCandidate *function_type, _BYTE *defining_inline) __asm__("FUN_0042a436");

SdsNominalRecordCandidate *__cdecl cxx_member_definition(int scope_kind, int explicit_storage_class, int explicit_type_seen, SdsTypeHeaderCandidate *function_type, _BYTE *defining_inline)
{
  SdsTypeHeaderCandidate type_header;
  int byte_count;
  int marked_count;
  SdsTypeHeaderCandidate prepared_type;
  SdsNominalRecordCandidate *formal_record;
  SdsNominalRecordCandidate *lookup_class;
  SdsNominalRecordCandidate *start;
  SdsNominalRecordCandidate *matching_member_function;
  SdsNominalRecordCandidate *cursor;

  lookup_class = name_lookup_cache.scopes[name_lookup_cache.depth - 1];
  if ( !lib_strcmp(lookup_class->name_prefix_30, identifier_text) )
  {
    if ( header_is_function(function_type) )
    {
      if ( explicit_type_seen )
      {
        ccm_raw_template_message(str_constructor_destructor_cannot_ha);
      }
      else if ( cxx_lookup_pending )
      {
        function_type->kind_qualifiers = 1;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
      else
      {
        copy_type_derivations(function_type, (int)&prepared_type, 2);
        if ( lookup_class->record_class_14 == 't' )
          prepared_type.kind_qualifiers = 10;
        else
          prepared_type.kind_qualifiers = 12;
        prepared_type.derivation_count = 2;
        set_derivation((int)&prepared_type, 1, 4, 0);
        set_derivation_at((int)&prepared_type, 2, 0, (int)lookup_class);
        copy_words8(function_type, &prepared_type);
        identifier_text[0] = 0;
      }
    }
    else
    {
      ccm_raw_template_message(str_constructor_destructor_must_be_f);
    }
  }
  else if ( cxx_lookup_pending )
  {
    ccm_raw_template_message(str_illegal_use_of_complement_operat);
  }
  matching_member_function = cxx_find_matching_member_function(lookup_class, function_type);
  if ( !identifier_text[0] || identifier_text[0] == '~' )
    cxx_append_identifier_component(lookup_class->name_prefix_30);
  cxx_prefix_scope_to_identifier(&name_lookup_cache);
  if ( matching_member_function )
  {
    if ( cxx_scope_qualifier && !cxx_operator_symbol )
    {
      if ( header_is_function(function_type) )
      {
        if ( cxx_count_function_parameters(&marked_count, function_type, 8u) )
          ccm_raw_template_message(str_conversion_function_cannot_have_a);
      }
      else
      {
        ccm_raw_template_message(str_operator_applies_only_to_funct);
      }
      if ( explicit_type_seen )
        ccm_raw_template_message(str_conversion_function_cannot_have_r);
      copy_words8(function_type, &matching_member_function->type_header_18.kind_qualifiers);
    }
    if ( header_is_function(function_type) )
    {
      if ( (matching_member_function->flags_08 & 0x2000000) != 0 )
      {
        start = (SdsNominalRecordCandidate *)ccm_function_descriptor(function_type);
        formal_record = *next_parameter_record(&cursor, &start);
        if ( formal_record->record_class_14 != 's' && !lib_strcmp(formal_record->name_prefix_30, ccm1q_ref_004a54d0) )
        {
          byte_count = 0;
          copy_words8(&prepared_type, &formal_record->type_header_18.kind_qualifiers);
          allocate_member_offset(&byte_count, &prepared_type, 3, nullptr);
          cursor = formal_record->next;
          formal_record = start;
          start->next = cursor;
          if ( (formal_record->flags_04 & 2) != 0 )
          {
            byte_count = ((*(_DWORD *)&formal_record->flags_04 & 0x1FFFCu) >> 2) - byte_count;
            if ( byte_count )
            {
              *(_DWORD *)&formal_record->flags_04 = (4 * byte_count) & 0x1FFFC | *(_DWORD *)&formal_record->flags_04 & 0xFFFE0003;
            }
            else
            {
              *(_DWORD *)&formal_record->flags_04 &= ~2u;
              *(_DWORD *)&formal_record->flags_04 &= 0xFFFE0003;
            }
          }
        }
      }
      else
      {
        cursor = cxx_find_unmarked_nonpure_virtual(lookup_class);
        if ( cursor && cursor == matching_member_function )
        {
          if ( *defining_inline )
          {
            matching_member_function->flags_08 |= 0x4000u;
            cursor = cxx_find_unmarked_nonpure_virtual(lookup_class);
            if ( !cursor )
              append_symbol_to_block_list(lookup_class, &cxx_deferred_definitions);
          }
          else
          {
            append_symbol_to_block_list(lookup_class, &cxx_deferred_definitions);
          }
        }
      }
    }
    else if ( (matching_member_function->flags_08 & 0x2000000) != 0 )
    {
      if ( types_assignable(function_type, &matching_member_function->type_header_18.kind_qualifiers, 1) )
      {
        if ( type_base_code_is_768(function_type) )
        {
          if ( type_base_code_is_768(&matching_member_function->type_header_18) )
          {
            if ( !ccm_header_mode_word(function_type) )
            {
              byte_count = ccm_header_mode_word(&matching_member_function->type_header_18);
              if ( byte_count )
              {
                copy_type_derivations(function_type, (int)&type_header, 0);
                marked_count = ccm_derivation_kind(&type_header);
                set_derivation((int)&type_header, 0, marked_count, byte_count);
                copy_words8(function_type, &type_header);
              }
            }
          }
        }
      }
      else
      {
        report_error_with_text(str_type_mismatch_on, (int)identifier_text);
      }
    }
    else
    {
      report_error_with_text(str_not_static_or_function_memb, (int)identifier_text);
    }
    if ( explicit_storage_class )
      ccm_raw_template_message(str_invalid_storage_class_for_member_004a54fc);
    if ( scope_kind != 1 )
      ccm_raw_template_message(str_static_members_can_be_defined_on);
  }
  else
  {
    report_error_with_text(str_undefined_member, (int)identifier_text);
  }
  return matching_member_function;
}
