/* Resolves the current qualified or unqualified identifier as a destructor, operator or ordinary member and records any base path and access result. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
extern int cxx_lookup_pending;
extern int cxx_explicit_scope;
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern int next_token();
extern int __cdecl cxx_parse_qualified_destructor_name(int *, SdsClassLookupState *);
extern char identifier_text[256];
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags);
extern void __cdecl cxx_parse_operator_name(int *, SdsTypeHeader *);
extern int cxx_operator_symbol;
extern SdsTypeHeader cxx_operator_type;
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char lookup_mode);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern int __cdecl ccm_find_internal_symbol(char);
extern int scope_stack_top;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);
SdsSymbol *__cdecl cxx_lookup_name(int initial_token, int force_unqualified, SdsClassLookupState *lookup_scope, SdsTypeHeader **path_out, int *access_out);

SdsSymbol *__cdecl cxx_lookup_name(
        int initial_token,
        int force_unqualified,
        SdsClassLookupState *lookup_scope,
        SdsTypeHeader **path_out,
        int *access_out)
{
  int saved_destructor_flag;
  int saved_qualified_flag;
  SdsClassLookupState saved_lookup;
  SdsSymbol *cursor;
  SdsSymbol *member_out;
  int use_supplied_scope;
  int lookup_flags;

  lookup_flags = 0;
  cxx_lookup_pending = 0;
  use_supplied_scope = lookup_scope->depth != -1;
  if ( use_supplied_scope )
  {
    if ( cxx_explicit_scope && !lookup_scope->depth )
      lookup_flags = 16;
  }
  else
  {
    cxx_explicit_scope = 0;
    if ( force_unqualified )
    {
      lookup_scope->depth = 0;
      lookup_flags = 16;
    }
    else
    {
      cxx_copy_lookup_state(lookup_scope, &cxx_class_depth);
    }
  }
  if ( use_supplied_scope )
  {
    if ( !identifier_text[0] )
    {
      initial_token = next_token();
      if ( initial_token != TOKEN_KEYWORD_OPERATOR )
      {
        cxx_lookup_pending = cxx_parse_qualified_destructor_name(&initial_token, lookup_scope);
        if ( !cxx_lookup_pending )
          return 0;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
    }
  }
  if ( initial_token == TOKEN_IDENTIFIER && !use_supplied_scope && cxx_lookup_scope_name(lookup_scope, &initial_token, lookup_flags) )
  {
    if ( initial_token != TOKEN_IDENTIFIER )
    {
      initial_token = next_token();
      if ( initial_token != TOKEN_KEYWORD_OPERATOR )
      {
        cxx_lookup_pending = cxx_parse_qualified_destructor_name(&initial_token, lookup_scope);
        if ( !cxx_lookup_pending )
          return 0;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
    }
    cxx_explicit_scope = 1;
  }
  if ( initial_token == TOKEN_KEYWORD_OPERATOR )
  {
    saved_qualified_flag = cxx_explicit_scope;
    saved_destructor_flag = cxx_lookup_pending;
    if ( cxx_explicit_scope )
      cxx_copy_lookup_state(&saved_lookup, lookup_scope);
    cxx_parse_operator_name(&cxx_operator_symbol, &cxx_operator_type);
    cxx_explicit_scope = saved_qualified_flag;
    cxx_lookup_pending = saved_destructor_flag;
    if ( saved_qualified_flag )
      cxx_copy_lookup_state(lookup_scope, &saved_lookup);
  }
  if ( cxx_explicit_scope && lookup_scope->depth )
  {
    cursor = lookup_scope->scopes[lookup_scope->depth - 1];
    if ( cxx_lookup_pending )
    {
      member_out = cxx_find_nested_tag(cursor, 0);
      *path_out = 0;
      *access_out = 0;
    }
    else
    {
      initial_token = cxx_find_member_in_class(cursor, &member_out, path_out, access_out, 2);
      if ( initial_token > 0 )
        cxx_report_ambiguous_lookup((int)cursor, (int)*path_out, 0);
    }
  }
  else
  {
    if ( lookup_flags )
    {
      member_out = (SdsSymbol *)ccm_find_internal_symbol(lookup_flags);
    }
    else if ( lookup_scope->depth )
    {
      member_out = 0;
      if ( *(unsigned short *)(scope_stack_top + 2) )
      {
        member_out = (SdsSymbol *)ccm_find_internal_symbol(8);
        if ( member_out )
        {
          if ( cxx_symbol_scope_id(lookup_scope->scopes[0]) >= (int)cxx_symbol_scope_id(member_out) )
            member_out = 0;
        }
      }
      if ( member_out )
      {
        lookup_scope->depth = 0;
      }
      else
      {
        member_out = cxx_find_in_lookup_scopes(path_out, &initial_token, access_out, lookup_scope, 2);
        if ( initial_token > 0 )
          cxx_report_ambiguous_lookup((int)lookup_scope->scopes[lookup_scope->depth - 1], (int)*path_out, 0);
      }
    }
    else
    {
      member_out = (SdsSymbol *)ccm_find_internal_symbol(0);
    }
    if ( !member_out )
      member_out = (SdsSymbol *)ccm_find_internal_symbol(lookup_flags | 1);
    if ( member_out
      && (member_out->flags & 0x20) != 0
      && *(unsigned short *)scope_stack_top != member_out->payload )
    {
      return 0;
    }
  }
  return member_out;
}
