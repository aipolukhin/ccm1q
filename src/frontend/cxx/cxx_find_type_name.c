/* Resolves qualified and unqualified typedef or tag names, records the class search state and checks access when applicable. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern int __cdecl cxx_lookup_scope_name(void *lookup_state, int *token_out, int lookup_flags);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);
extern char identifier_text;
extern SdsSymbol *cxx_access_symbol;
extern SdsTypeHeader *cxx_access_class;
extern int cxx_access_flags;
extern char __cdecl cxx_check_member_access(SdsSymbol *member_record, int qualified_lookup, SdsSymbol *declaring_class, SdsTypeHeader *base_path, int inherited_access, SdsTypeHeader *receiver_type, int check_static_context);
extern int nominal_record_unflagged();
extern int __cdecl ccm_find_internal_symbol(char);
extern const unsigned short *scope_stack_top;
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern unsigned short symbol_length_limit;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);
SdsSymbol *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out);

SdsSymbol *__cdecl cxx_find_type_name(SdsClassLookupState *scope_search, int start_at_global_scope, int *qualification_out)
{
  int resolved_access;
  int matched_scope_name;
  int next_code;
  SdsTypeHeader *member_path;
  SdsSymbol *symbol;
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
      symbol = 0;
      identifier_text = 0;
    }
    if ( !symbol
      || (symbol->record_class != SDS_SYMBOL_TYPEDEF
      && symbol->record_class != SDS_SYMBOL_STRUCT_TAG
      && symbol->record_class != SDS_SYMBOL_UNION_TAG
      && symbol->record_class != SDS_SYMBOL_ENUM_TAG) )
    {
      symbol = 0;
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
          0,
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
      symbol = (SdsSymbol *)ccm_find_internal_symbol(lookup_flags);
    }
    else if ( scope_search->depth )
    {
      symbol = 0;
      if ( scope_stack_top[1] )
      {
        symbol = (SdsSymbol *)ccm_find_internal_symbol(8);
        if ( symbol )
        {
          if ( cxx_symbol_scope_id(scope_search->scopes[0]) >= (int)cxx_symbol_scope_id(symbol) )
            symbol = 0;
        }
      }
      if ( symbol )
      {
        scope_search->depth = 0;
      }
      else
      {
        SdsSymbol *scope = scope_search->scopes[scope_search->depth - 1];
        if ( !lib_strncmp(scope->name, &identifier_text, symbol_length_limit) )
        {
          symbol = scope;
          member_path = 0;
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
      symbol = (SdsSymbol *)ccm_find_internal_symbol(0);
    }
    if ( symbol )
    {
      if ( symbol->record_class == SDS_SYMBOL_TYPEDEF
        || symbol->record_class == SDS_SYMBOL_STRUCT_TAG
        || symbol->record_class == SDS_SYMBOL_UNION_TAG
        || symbol->record_class == SDS_SYMBOL_ENUM_TAG )
      {
        if ( scope_search->depth && !matched_scope_name )
          cxx_check_member_access(
            symbol,
            0,
            scope_search->scopes[scope_search->depth - 1],
            member_path,
            resolved_access,
            0,
            0);
      }
      else
      {
        symbol = 0;
        scope_search->depth = 0;
        if ( scope_stack_top[1] && !lookup_flags )
          symbol = (SdsSymbol *)ccm_find_internal_symbol(9);
      }
    }
    else
    {
      symbol = (SdsSymbol *)ccm_find_internal_symbol(lookup_flags | 1);
      scope_search->depth = 0;
    }
    if ( lookup_flags )
      *qualification_out = 1;
    return symbol;
  }
}
