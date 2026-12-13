/* Parses base class access, virtual qualification and names, allocates base members, and reports the primary base derivation index. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int next_token();
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_multiple_access_specifier_for_ba[];
extern char *copy_token_name();
extern SdsSymbol *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out);
extern char str_union_cannot_be_base_class[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_specified_as_base_class_mor[];
extern char identifier_text;
extern int __cdecl cxx_class_base_relationship(int target_class, SdsSymbol *base_scan);
extern char str_inaccessible_base_of_previ[];
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char anonymous_base_record_name[4];
extern int __cdecl make_tagged_type(int, int);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern unsigned int __cdecl cxx_allocate_virtual_member_offset(int *, SdsTypeHeader *type_header);
extern int allocation_size;
extern char str_invalid_base_class_name[];
extern char str_base_class_name_expected[];
extern char str_name_missing_from_base_class_lis[];
extern int unget_token();
extern int __cdecl expect_token(int);
extern int cxx_base_flags;
extern int __cdecl cxx_count_inherited_pure_virtuals(SdsSymbol *, SdsSymbol **visited, int *count);
int __cdecl cxx_parse_base_classes(SdsSymbol *derived_class, int private_default);

int __cdecl cxx_parse_base_classes(SdsSymbol *derived_class, int private_default)
{
  unsigned int existing_base_type;
  int inherited_pure_count;
  int start_at_global_scope;
  int base_member_offset;
  SdsClassLookupState scope_search;
  /* The PE passes a 256-byte stack area beginning at [ebp-0x124]. */
  SdsSymbol *visited_bases[64];
  int base_token;
  int access_token;
  SdsTypeHeader base_member_type;
  int virtual_base_token;
  int class_kind_or_relationship;
  SdsSymbol *base_member_view;
  int target_class;
  SdsSymbol *record;

  inherited_pure_count = 0;
  while ( 1 )
  {
    access_token = 0;
    virtual_base_token = 0;
    base_token = next_token();
    if ( base_token == TOKEN_LEFT_BRACE )
      break;
    while ( base_token == TOKEN_KEYWORD_VIRTUAL || base_token == TOKEN_KEYWORD_PRIVATE || base_token == TOKEN_KEYWORD_PROTECTED || base_token == TOKEN_KEYWORD_PUBLIC )
    {
      if ( base_token == TOKEN_KEYWORD_VIRTUAL )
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
    if ( base_token == TOKEN_LEFT_BRACE )
      break;
    start_at_global_scope = 0;
    if ( base_token == TOKEN_SCOPE )
    {
      start_at_global_scope = 1;
      base_token = next_token();
    }
    if ( base_token == TOKEN_IDENTIFIER )
    {
      copy_token_name();
      target_class = (int)cxx_find_type_name(&scope_search, start_at_global_scope, &base_token);
      if ( target_class && ((class_kind_or_relationship = *(char *)(target_class + 20), class_kind_or_relationship == 116) || class_kind_or_relationship == 118) )
      {
        if ( class_kind_or_relationship == 118 )
          ccm_raw_template_message(str_union_cannot_be_base_class);
        base_member_view = (SdsSymbol *)target_class;
        if ( !*(unsigned int *)(target_class + 4) && base_member_view->type_header.kind_qualifiers )
          target_class = ccm_function_descriptor(&base_member_view->type_header);
        record = derived_class;
        while ( 1 )
        {
          record = next_base_class_record(record);
          if ( !record )
            break;
          existing_base_type = ccm_function_descriptor(&record->type_header);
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
            base_member_view = (SdsSymbol *)*ccm_create_internal_symbol((int *)&record, anonymous_base_record_name, SDS_SYMBOL_BASE_CLASS, 0);
            make_tagged_type((int)&base_member_view->type_header, target_class);
            base_member_view = record;
            if ( !access_token && private_default || access_token == 119 )
            {
              base_member_view->flags |= 0x800u;
            }
            else if ( access_token == 120 )
            {
              base_member_view->flags |= 0x1000u;
            }
            if ( virtual_base_token )
            {
              base_member_view->flags |= 0x2000000u;
              base_member_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
              base_member_type.derivation_count = 1;
              base_member_type.derivation_index = -4;
              base_member_type.derivation_table = 0;
            }
            else
            {
              copy_words8((unsigned int *)&base_member_type, (const unsigned int *)&base_member_view->type_header);
            }
            base_member_offset = cxx_allocate_virtual_member_offset(&allocation_size, &base_member_type);
            record->payload = base_member_offset;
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
    if ( base_token != TOKEN_COMMA )
      goto finish_base_list;
  }
  ccm_raw_template_message(str_name_missing_from_base_class_lis);
finish_base_list:
  unget_token();
  expect_token(TOKEN_LEFT_BRACE);
  if ( inherited_pure_count )
  {
    inherited_pure_count = 0;
    cxx_base_flags = cxx_count_inherited_pure_virtuals(derived_class, visited_bases, &inherited_pure_count);
  }
  record = next_base_class_record(derived_class);
  if ( !record )
    return 0;
  base_member_view = record;
  if ( (record->flags & 0x2000000) != 0 )
    return 0;
  record = (SdsSymbol *)ccm_function_descriptor(&base_member_view->type_header);
  if ( (record->flags & 0x10) == 0 )
    return 0;
  derived_class->flags |= 0x10u;
  return record->type_header.derivation_index;
}
