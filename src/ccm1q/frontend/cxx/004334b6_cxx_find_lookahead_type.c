/* 004334b6 cxx_find_lookahead_type (READ: IDA. Resolves a type name in active class or ordinary scopes for speculative declaration parsing, without issuing access diagnostics.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");
SdsNominalRecordCandidate *__cdecl cxx_find_lookahead_type(int flags, SdsClassLookupState *lookup_state) __asm__("FUN_004334b6");

SdsNominalRecordCandidate *__cdecl cxx_find_lookahead_type(int flags, SdsClassLookupState *lookup_state)
{
  SdsNominalRecordCandidate *symbol;
  if ( flags )
    symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(flags);
  else if ( lookup_state->depth )
  {
    symbol = nullptr;
    if ( scope_stack_top[1] )
    {
      symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(8);
      if ( symbol && cxx_symbol_scope_id(lookup_state->scopes[0])
          >= cxx_symbol_scope_id(symbol) )
        symbol = nullptr;
    }
    if ( !symbol )
    {
      SdsNominalRecordCandidate *scope = lookup_state->scopes[lookup_state->depth - 1];
      if ( !lib_strncmp(scope->name_prefix_30, &identifier_text, symbol_length_limit) )
        symbol = scope;
    }
    if ( !symbol )
    {
      SdsTypeHeaderCandidate *path;
      int lookup_detail;
      symbol = cxx_find_in_lookup_scopes(&path, &lookup_detail, &lookup_detail, lookup_state, 2);
    }
  }
  else
    symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);

  if ( !symbol )
    return (SdsNominalRecordCandidate *)ccm_find_internal_symbol(flags | 1);
  switch ( symbol->record_class_14 )
  {
    case 'c':
    case 't':
    case 'v':
    case 'x':
      return symbol;
  }
  if ( scope_stack_top[1] && !flags )
    return (SdsNominalRecordCandidate *)ccm_find_internal_symbol(9);
  return nullptr;
}
