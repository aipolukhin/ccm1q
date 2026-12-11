/* 0042c82a cxx_lookup_name (READ: IDA. Resolves the current qualified or unqualified identifier as a destructor, operator or ordinary member and records any base path and access result.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern int cxx_lookup_pending __asm__("DAT_004bdc04");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl cxx_parse_qualified_destructor_name(int *, SdsClassLookupState *) __asm__("FUN_0043ab51");
extern char identifier_text[256] __asm__("DAT_004be4e0");
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags) __asm__("FUN_0042a0e1");
extern void __cdecl cxx_parse_operator_name(int *, SdsTypeHeaderCandidate *) __asm__("FUN_00463880");
extern int cxx_operator_symbol __asm__("DAT_004bdc08");
extern SdsTypeHeaderCandidate cxx_operator_type __asm__("DAT_004bdbb0");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char lookup_mode) __asm__("FUN_004308cc");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");
SdsNominalRecordCandidate *__cdecl cxx_lookup_name(int initial_token, int force_unqualified, SdsClassLookupState *lookup_scope, SdsTypeHeaderCandidate **path_out, int *access_out) __asm__("FUN_0042c82a");

SdsNominalRecordCandidate *__cdecl cxx_lookup_name(
        int initial_token,
        int force_unqualified,
        SdsClassLookupState *lookup_scope,
        SdsTypeHeaderCandidate **path_out,
        int *access_out)
{
  int saved_destructor_flag;
  int saved_qualified_flag;
  SdsClassLookupState saved_lookup;
  SdsNominalRecordCandidate *cursor;
  SdsNominalRecordCandidate *member_out;
  BOOL use_supplied_scope;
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
      if ( initial_token != 118 )
      {
        cxx_lookup_pending = cxx_parse_qualified_destructor_name(&initial_token, lookup_scope);
        if ( !cxx_lookup_pending )
          return nullptr;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
    }
  }
  if ( initial_token == 57 && !use_supplied_scope && cxx_lookup_scope_name(lookup_scope, &initial_token, lookup_flags) )
  {
    if ( initial_token != 57 )
    {
      initial_token = next_token();
      if ( initial_token != 118 )
      {
        cxx_lookup_pending = cxx_parse_qualified_destructor_name(&initial_token, lookup_scope);
        if ( !cxx_lookup_pending )
          return nullptr;
        identifier_text[0] = '~';
        identifier_text[1] = 0;
      }
    }
    cxx_explicit_scope = 1;
  }
  if ( initial_token == 118 )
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
      *path_out = nullptr;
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
      member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_flags);
    }
    else if ( lookup_scope->depth )
    {
      member_out = nullptr;
      if ( *(_WORD *)(scope_stack_top + 2) )
      {
        member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(8);
        if ( member_out )
        {
          if ( cxx_symbol_scope_id(lookup_scope->scopes[0]) >= (int)cxx_symbol_scope_id(member_out) )
            member_out = nullptr;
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
      member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
    }
    if ( !member_out )
      member_out = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_flags | 1);
    if ( member_out
      && (member_out->flags_08 & 0x20) != 0
      && *(unsigned __int16 *)scope_stack_top != *(_DWORD *)&member_out->flags_04 )
    {
      return nullptr;
    }
  }
  return member_out;
}
