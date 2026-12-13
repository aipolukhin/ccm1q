/* Resolves a type name in active class or ordinary scopes for speculative declaration parsing, without issuing access diagnostics. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int __cdecl ccm_find_internal_symbol(char);
extern const unsigned short *scope_stack_top;
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char identifier_text;
extern unsigned short symbol_length_limit;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);
SdsSymbol *__cdecl cxx_find_lookahead_type(int flags, SdsClassLookupState *lookup_state);

SdsSymbol *__cdecl cxx_find_lookahead_type(int flags, SdsClassLookupState *lookup_state)
{
  SdsSymbol *symbol;
  if ( flags )
    symbol = (SdsSymbol *)ccm_find_internal_symbol(flags);
  else if ( lookup_state->depth )
  {
    symbol = 0;
    if ( scope_stack_top[1] )
    {
      symbol = (SdsSymbol *)ccm_find_internal_symbol(8);
      if ( symbol && cxx_symbol_scope_id(lookup_state->scopes[0])
          >= cxx_symbol_scope_id(symbol) )
        symbol = 0;
    }
    if ( !symbol )
    {
      SdsSymbol *scope = lookup_state->scopes[lookup_state->depth - 1];
      if ( !lib_strncmp(scope->name, &identifier_text, symbol_length_limit) )
        symbol = scope;
    }
    if ( !symbol )
    {
      SdsTypeHeader *path;
      int lookup_detail;
      symbol = cxx_find_in_lookup_scopes(&path, &lookup_detail, &lookup_detail, lookup_state, 2);
    }
  }
  else
    symbol = (SdsSymbol *)ccm_find_internal_symbol(0);

  if ( !symbol )
    return (SdsSymbol *)ccm_find_internal_symbol(flags | 1);
  switch ( symbol->record_class )
  {
    case SDS_SYMBOL_TYPEDEF:
    case SDS_SYMBOL_STRUCT_TAG:
    case SDS_SYMBOL_UNION_TAG:
    case SDS_SYMBOL_ENUM_TAG:
      return symbol;
  }
  if ( scope_stack_top[1] && !flags )
    return (SdsSymbol *)ccm_find_internal_symbol(9);
  return 0;
}
