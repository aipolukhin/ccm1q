/* Advances to a same-name symbol. Top-level records use the scope stack and symbol chain. Class members use the nominal record iterator. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "frontend_scope.h"
#include "nominal_record_fields.h"
#include "symbol_kinds.h"

extern SdsScopeEntry *scope_stack_top;
int lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern unsigned short symbol_length_limit;
SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
SdsSymbol *cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags)
{
  const SdsScopeEntry *scope_entry;
  SdsSymbol *candidate_symbol;

  if ( initial_symbol->record_class != SDS_SYMBOL_MEMBER )
  {
    for ( candidate_symbol = *cxx_symbol_hash_next_slot(initial_symbol);
          ;
          candidate_symbol = *cxx_symbol_hash_next_slot(candidate_symbol) )
    {
      if ( !candidate_symbol )
        return 0;
      const unsigned short scope_id = cxx_symbol_scope_id(candidate_symbol);
      if ( (scope_stack_top->lookup_floor > scope_id && (lookup_flags & SDS_LOOKUP_AT_OR_ABOVE_FLOOR) != 0)
          || (!scope_id && (lookup_flags & SDS_LOOKUP_STOP_AT_FILE_SCOPE) != 0) )
      {
        return 0;
      }
      if ( (lookup_flags & SDS_LOOKUP_FILE_SCOPE_ONLY) != 0 )
      {
        if ( scope_id )
          continue;
      }
      else
      {
        for ( scope_entry = scope_stack_top; scope_entry->scope_number && scope_id != scope_entry->scope_number; ++scope_entry )
          ;
        if ( scope_id != scope_entry->scope_number )
          continue;
      }
      if ( !lib_strncmp(candidate_symbol->name, initial_symbol->name, symbol_length_limit)
        && candidate_symbol->record_class != SDS_SYMBOL_STRUCT_TAG
        && candidate_symbol->record_class != SDS_SYMBOL_UNION_TAG
        && candidate_symbol->record_class != SDS_SYMBOL_ENUM_TAG )
      {
        return candidate_symbol;
      }
    }
  }
  candidate_symbol = initial_symbol;
  while ( 1 )
  {
    next_member_record(&candidate_symbol, &candidate_symbol);
    if ( !candidate_symbol || candidate_symbol->record_class != SDS_SYMBOL_MEMBER )
      break;
    if ( !lib_strncmp(candidate_symbol->name, initial_symbol->name, symbol_length_limit) )
      return candidate_symbol;
  }
  return 0;
}
