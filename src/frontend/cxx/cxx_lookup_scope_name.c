/* Consumes class qualifiers before ::, resolving each name through the active scope list, base classes and access checks. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "symbol_kinds.h"
extern int peek_token();
extern int next_token();
extern int __cdecl cxx_find_member_in_class(SdsSymbol *, SdsSymbol **, SdsTypeHeader **, int *, char);
extern char __cdecl cxx_report_ambiguous_lookup(int, int, int);
extern char __cdecl cxx_check_member_access(SdsSymbol *, int, SdsSymbol *, SdsTypeHeader *, int, SdsTypeHeader *source, int);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **, int *, int *, void *, char);
extern int __cdecl ccm_find_internal_symbol(char);
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_type_name_before[];
extern char identifier_text;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern void *__cdecl cxx_push_class_scope(void *, SdsSymbol *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_maximum_number_of_class_qualifie[];
extern char *copy_token_name();
extern int unget_token();
int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags);

int __cdecl cxx_lookup_scope_name_with_unqualified_token(void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out);

int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags)
{
  int unqualified_token;
  return cxx_lookup_scope_name_with_unqualified_token(lookup_state, token_out, lookup_flags, &unqualified_token);
}

int __cdecl cxx_lookup_scope_name_with_unqualified_token(void *lookup_state, int *token_out, int lookup_flags, int *unqualified_token_out)
{
  int lookup_status;
  int inherited_access;
  unsigned int local_lookup_state[17];
  int following_token;
  SdsTypeHeader *lookup_path;
  SdsSymbol *scope_record;
  SdsTypeHeader *member_path;
  SdsSymbol *found_member;

  *token_out = TOKEN_IDENTIFIER;
  *unqualified_token_out = 0;
  int initial_lookahead = peek_token();
  if ( initial_lookahead != TOKEN_SCOPE )
  {
    *unqualified_token_out = initial_lookahead;
    return 0;
  }
  scope_record = 0;
  while ( 1 )
  {
    *token_out = next_token();
    following_token = next_token();
    if ( scope_record )
    {
      lookup_status = cxx_find_member_in_class(scope_record, &found_member, &member_path, &inherited_access, 1);
      if ( lookup_status > 0 )
        cxx_report_ambiguous_lookup((int)scope_record, (int)member_path, 0);
      if ( found_member )
        cxx_check_member_access(found_member, 1, scope_record, member_path, inherited_access, 0, 0);
      scope_record = found_member;
    }
    else
    {
      cxx_copy_lookup_state(local_lookup_state, lookup_state);
      if ( CCM1Q_LOW_U16(local_lookup_state[0]) )
      {
        scope_record = cxx_find_in_lookup_scopes(&lookup_path, &lookup_status, &inherited_access, local_lookup_state, lookup_flags | 2);
        if ( scope_record )
        {
          if ( !CCM1Q_LOW_U16(local_lookup_state[0]) )
          {
            if ( scope_record->record_class != SDS_SYMBOL_TYPEDEF
              && scope_record->record_class != SDS_SYMBOL_STRUCT_TAG
              && scope_record->record_class != SDS_SYMBOL_UNION_TAG
              && scope_record->record_class != SDS_SYMBOL_ENUM_TAG )
            {
              scope_record = 0;
            }
          }
        }
        if ( lookup_status > 0 )
          cxx_report_ambiguous_lookup(local_lookup_state[CCM1Q_LOW_I16(local_lookup_state[0])], (int)lookup_path, 0);
        if ( scope_record && CCM1Q_LOW_U16(local_lookup_state[0]) )
          cxx_check_member_access(scope_record, 0, (SdsSymbol *)local_lookup_state[CCM1Q_LOW_I16(local_lookup_state[0])], lookup_path, inherited_access, 0, 0);
      }
      if ( !scope_record )
      {
        CCM1Q_LOW_U16(local_lookup_state[0]) = 0;
        scope_record = (SdsSymbol *)ccm_find_internal_symbol(lookup_flags | 1);
      }
    }
    if ( !scope_record
      || (scope_record->record_class != SDS_SYMBOL_STRUCT_TAG
          && scope_record->record_class != SDS_SYMBOL_UNION_TAG
          && (scope_record->record_class != SDS_SYMBOL_TYPEDEF
              || scope_record->type_header.derivation_count
              || ((lookup_status = scope_record->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK), lookup_status != 10 && lookup_status != 12))) )
    {
      report_error_with_text(str_invalid_type_name_before, (int)&identifier_text);
      return 0;
    }
    if ( scope_record->record_class == SDS_SYMBOL_TYPEDEF || (scope_record->flags & 0x4000) != 0 )
    {
      scope_record = (SdsSymbol *)struct_descriptor(&scope_record->type_header);
      cxx_push_class_scope(local_lookup_state, scope_record);
    }
    else
    {
      if ( !scope_record->payload && scope_record->type_header.kind_qualifiers )
        scope_record = (SdsSymbol *)ccm_function_descriptor(&scope_record->type_header);
      if ( CCM1Q_LOW_I16(local_lookup_state[0]) == 16 )
      {
        ccm_raw_template_message(str_maximum_number_of_class_qualifie);
        CCM1Q_LOW_U16(local_lookup_state[0]) = 15;
      }
      local_lookup_state[CCM1Q_LOW_I16(local_lookup_state[0]) + 1] = (unsigned int)scope_record;
      ++CCM1Q_LOW_U16(local_lookup_state[0]);
    }
    if ( following_token != TOKEN_IDENTIFIER )
      break;
    copy_token_name();
    *token_out = TOKEN_IDENTIFIER;
    if ( peek_token() != TOKEN_SCOPE )
      goto save_lookup_state;
  }
  unget_token();
save_lookup_state:
  cxx_copy_lookup_state(lookup_state, local_lookup_state);
  return 1;
}
