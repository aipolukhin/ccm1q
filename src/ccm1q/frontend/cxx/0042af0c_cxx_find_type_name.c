/* 0042af0c cxx_find_type_name (READ: IDA. Resolves qualified and unqualified typedef or tag names, records the class search state and checks access when applicable.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags) __asm__("FUN_0042a0e1");
extern int __cdecl cxx_find_member_in_class(SdsNominalRecordCandidate *class_record, SdsNominalRecordCandidate **member_out, SdsTypeHeaderCandidate **path_out, int *access_out, char lookup_mode) __asm__("FUN_00430b7a");
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");
extern char identifier_text __asm__("DAT_004be4e0");
extern SdsNominalRecordCandidate *cxx_access_symbol __asm__("DAT_004bc44c");
extern SdsTypeHeaderCandidate *cxx_access_class __asm__("DAT_004bdc40");
extern int cxx_access_flags __asm__("DAT_004bdc3c");
extern char __cdecl cxx_check_member_access(SdsNominalRecordCandidate *member_record, int qualified_lookup, SdsNominalRecordCandidate *declaring_class, SdsTypeHeaderCandidate *base_path, int inherited_access, SdsTypeHeaderCandidate *receiver_type, int check_static_context) __asm__("FUN_00401411");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");
SdsNominalRecordCandidate *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out) __asm__("FUN_0042af0c");

SdsNominalRecordCandidate *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out)
{
  int resolved_access;
  int matched_scope_name;
  int next_code;
  SdsTypeHeaderCandidate *member_path;
  SdsNominalRecordCandidate *symbol;
  int lookup_flags;

  lookup_flags = 0;
  if ( start_at_global_scope )
  {
    lookup_flags = 16;
    scope_search->depth = 0;
  }
  else
  {
    cxx_copy_lookup_state(scope_search, &cxx_class_depth);
  }
  *qualification_out = cxx_lookup_scope_name(scope_search, &next_code, lookup_flags);
  if ( *qualification_out )
  {
    if ( next_code == 57 )
    {
      next_code = cxx_find_member_in_class(
                    scope_search->scopes[scope_search->depth - 1],
                    &symbol,
                    &member_path,
                    &resolved_access,
                    2);
      if ( next_code > 0 )
        cxx_report_ambiguous_lookup((int)scope_search->scopes[scope_search->depth - 1], (int)member_path, 0);
    }
    else
    {
      symbol = nullptr;
      identifier_text = 0;
    }
    if ( !symbol
      || (symbol->record_class_14 != 'c'
      && symbol->record_class_14 != 't'
      && symbol->record_class_14 != 'v'
      && symbol->record_class_14 != 'x') )
    {
      symbol = nullptr;
    }
    if ( symbol )
    {
      if ( nominal_record_unflagged() )
      {
        cxx_access_symbol = symbol;
        cxx_access_class = member_path;
        cxx_access_flags = resolved_access;
      }
      else
      {
        cxx_check_member_access(
          symbol,
          1,
          scope_search->scopes[scope_search->depth - 1],
          member_path,
          resolved_access,
          nullptr,
          0);
      }
    }
    return symbol;
  }
  else
  {
    matched_scope_name = 0;
    if ( lookup_flags )
    {
      symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_flags);
    }
    else if ( scope_search->depth )
    {
      symbol = nullptr;
      if ( scope_stack_top[1] )
      {
        symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(8);
        if ( symbol )
        {
          if ( cxx_symbol_scope_id(scope_search->scopes[0]) >= (int)cxx_symbol_scope_id(symbol) )
            symbol = nullptr;
        }
      }
      if ( symbol )
      {
        scope_search->depth = 0;
      }
      else
      {
        SdsNominalRecordCandidate *scope = scope_search->scopes[scope_search->depth - 1];
        if ( !lib_strncmp(scope->name_prefix_30, &identifier_text, symbol_length_limit) )
        {
          symbol = scope;
          member_path = nullptr;
          resolved_access = 0;
          --scope_search->depth;
          matched_scope_name = 1;
        }
      }
      if ( !symbol )
      {
        symbol = cxx_find_in_lookup_scopes(&member_path, &next_code, &resolved_access, scope_search, 2);
        if ( next_code > 0 )
          cxx_report_ambiguous_lookup((int)scope_search->scopes[scope_search->depth - 1], (int)member_path, 0);
      }
    }
    else
    {
      symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
    }
    if ( symbol )
    {
      if ( symbol->record_class_14 == 'c'
        || symbol->record_class_14 == 't'
        || symbol->record_class_14 == 'v'
        || symbol->record_class_14 == 'x' )
      {
        if ( scope_search->depth && !matched_scope_name )
          cxx_check_member_access(
            symbol,
            0,
            scope_search->scopes[scope_search->depth - 1],
            member_path,
            resolved_access,
            nullptr,
            0);
      }
      else
      {
        symbol = nullptr;
        scope_search->depth = 0;
        if ( scope_stack_top[1] && !lookup_flags )
          symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(9);
      }
    }
    else
    {
      symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(lookup_flags | 1);
      scope_search->depth = 0;
    }
    if ( lookup_flags )
      *qualification_out = 1;
    return symbol;
  }
}
