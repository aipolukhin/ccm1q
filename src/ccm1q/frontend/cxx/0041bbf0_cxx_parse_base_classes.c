/* 0041bbf0 cxx_parse_base_classes (READ: IDA. Parses base class access, virtual qualification and names, allocates base members, and reports the primary base derivation index.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int next_token() __asm__("FUN_0041a750");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_multiple_access_specifier_for_ba[] __asm__("s_multiple_access_specifier_for_ba_004a40e8");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern SdsNominalRecordCandidate *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out) __asm__("FUN_0042af0c");
extern char str_union_cannot_be_base_class[] __asm__("s_union_cannot_be_base_class_004a4148");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_specified_as_base_class_mor[] __asm__("s_'%s'_specified_as_base_class_mor_004a3fc8");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl cxx_class_base_relationship(int target_class, SdsNominalRecordCandidate *base_scan) __asm__("FUN_0042fa85");
extern char str_inaccessible_base_of_previ[] __asm__("s_'%s'_inaccessible;_base_of_previ_004a3ff8");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern char ccm1q_ref_004a4164[4] __asm__("DAT_004a4164");
extern int __cdecl make_tagged_type(int, int) __asm__("FUN_0045528d");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeaderCandidate *type_header) __asm__("FUN_0041f04b");
extern int allocation_size __asm__("DAT_004bdc20");
extern char str_invalid_base_class_name[] __asm__("s_invalid_base_class_name_004a4130");
extern char str_base_class_name_expected[] __asm__("s_base_class_name_expected_004a4114");
extern char str_name_missing_from_base_class_lis[] __asm__("s_name_missing_from_base_class_lis_004a4028");
extern int unget_token() __asm__("FUN_0041a869");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int cxx_base_flags __asm__("DAT_004bcc80");
extern int __cdecl cxx_count_inherited_pure_virtuals(SdsNominalRecordCandidate *, SdsNominalRecordCandidate **visited, int *count) __asm__("FUN_0048cd98");
int __cdecl cxx_parse_base_classes(SdsNominalRecordCandidate *derived_class, int private_default) __asm__("FUN_0041bbf0");

int __cdecl cxx_parse_base_classes(SdsNominalRecordCandidate *derived_class, int private_default)
{
  unsigned int existing_base_type;
  int inherited_pure_count;
  int start_at_global_scope;
  int base_member_offset;
  SdsClassLookupState scope_search;
  /* The PE passes a 256-byte stack area beginning at [ebp-0x124]. */
  SdsNominalRecordCandidate *visited_bases[64];
  int base_token;
  int access_token;
  SdsTypeHeaderCandidate base_member_type;
  int virtual_base_token;
  int class_kind_or_relationship;
  SdsNominalRecordCandidate *base_member_view;
  int target_class;
  SdsNominalRecordCandidate *record;

  inherited_pure_count = 0;
  while ( 1 )
  {
    access_token = 0;
    virtual_base_token = 0;
    base_token = next_token();
    if ( base_token == 39 )
      break;
    while ( base_token == 126 || base_token == 119 || base_token == 120 || base_token == 121 )
    {
      if ( base_token == 126 )
      {
        virtual_base_token = 126;
      }
      else
      {
        if ( access_token )
          ccm_raw_template_message(str_multiple_access_specifier_for_ba);
        access_token = base_token;
      }
      base_token = next_token();
    }
    if ( base_token == 39 )
      break;
    start_at_global_scope = 0;
    if ( base_token == 53 )
    {
      start_at_global_scope = 1;
      base_token = next_token();
    }
    if ( base_token == 57 )
    {
      copy_token_name();
      target_class = (int)cxx_find_type_name(&scope_search, start_at_global_scope, &base_token);
      if ( target_class && ((class_kind_or_relationship = *(char *)(target_class + 20), class_kind_or_relationship == 116) || class_kind_or_relationship == 118) )
      {
        if ( class_kind_or_relationship == 118 )
          ccm_raw_template_message(str_union_cannot_be_base_class);
        base_member_view = (SdsNominalRecordCandidate *)target_class;
        if ( !*(_DWORD *)(target_class + 4) && base_member_view->type_header_18.kind_qualifiers )
          target_class = ccm_function_descriptor(&base_member_view->type_header_18);
        record = derived_class;
        while ( 1 )
        {
          record = next_base_class_record(record);
          if ( !record )
            break;
          existing_base_type = ccm_function_descriptor(&record->type_header_18);
          if ( existing_base_type == target_class )
          {
            report_error_with_text(str_specified_as_base_class_mor, (int)&identifier_text);
            target_class = 0;
            break;
          }
        }
        if ( target_class )
        {
          class_kind_or_relationship = cxx_class_base_relationship(target_class, derived_class);
          if ( class_kind_or_relationship == 1 || class_kind_or_relationship == 2 && !virtual_base_token )
          {
            report_error_with_text(str_inaccessible_base_of_previ, (int)&identifier_text);
          }
          else
          {
            if ( *(char *)(target_class + 9) < 0 )
              inherited_pure_count = 1;
            base_member_view = (SdsNominalRecordCandidate *)*ccm_create_internal_symbol((int *)&record, ccm1q_ref_004a4164, 104, 0);
            make_tagged_type((int)&base_member_view->type_header_18, target_class);
            base_member_view = record;
            if ( !access_token && private_default || access_token == 119 )
            {
              base_member_view->flags_08 |= 0x800u;
            }
            else if ( access_token == 120 )
            {
              base_member_view->flags_08 |= 0x1000u;
            }
            if ( virtual_base_token )
            {
              base_member_view->flags_08 |= 0x2000000u;
              base_member_type.kind_qualifiers = 1;
              base_member_type.derivation_count = 1;
              base_member_type.derivation_index = -4;
              base_member_type.derivation_table = nullptr;
            }
            else
            {
              copy_words8((_DWORD *)&base_member_type, (const _DWORD *)&base_member_view->type_header_18);
            }
            base_member_offset = cxx_allocate_virtual_member_offset(&allocation_size, &base_member_type);
            *(_DWORD *)&record->flags_04 = base_member_offset;
          }
        }
      }
      else
      {
        ccm_raw_template_message(str_invalid_base_class_name);
      }
    }
    else
    {
      ccm_raw_template_message(str_base_class_name_expected);
    }
    base_token = next_token();
    if ( base_token != 44 )
      goto LABEL_51;
  }
  ccm_raw_template_message(str_name_missing_from_base_class_lis);
LABEL_51:
  unget_token();
  expect_token(39);
  if ( inherited_pure_count )
  {
    inherited_pure_count = 0;
    cxx_base_flags = cxx_count_inherited_pure_virtuals(derived_class, visited_bases, &inherited_pure_count);
  }
  record = next_base_class_record(derived_class);
  if ( !record )
    return 0;
  base_member_view = record;
  if ( (record->flags_08 & 0x2000000) != 0 )
    return 0;
  record = (SdsNominalRecordCandidate *)ccm_function_descriptor(&base_member_view->type_header_18);
  if ( (record->flags_08 & 0x10) == 0 )
    return 0;
  derived_class->flags_08 |= 0x10u;
  return record->type_header_18.derivation_index;
}
