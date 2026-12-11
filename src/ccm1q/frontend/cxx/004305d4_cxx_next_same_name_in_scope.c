/* 004305d4 cxx_next_same_name_in_scope (READ: IDA. Advances to a same-name symbol. Top-level records use the scope stack and symbol chain. Class members use the nominal record iterator.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
extern const unsigned short *scope_stack_top __asm__("DAT_004bcc24");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags) __asm__("FUN_004305d4");

SdsNominalRecordCandidate *__cdecl cxx_next_same_name_in_scope(SdsNominalRecordCandidate *initial_symbol, unsigned int lookup_flags)
{
  const unsigned short *scope_entry;
  SdsNominalRecordCandidate *candidate_symbol;

  if ( initial_symbol->record_class_14 != 'b' )
  {
    for ( candidate_symbol = *cxx_symbol_hash_next_slot(initial_symbol);
          ;
          candidate_symbol = *cxx_symbol_hash_next_slot(candidate_symbol) )
    {
      if ( !candidate_symbol )
        return nullptr;
      const unsigned short scope_id = cxx_symbol_scope_id(candidate_symbol);
      if ( (scope_stack_top[1] > scope_id && (lookup_flags & 4) != 0)
          || (!scope_id && (lookup_flags & 8) != 0) )
      {
        return nullptr;
      }
      if ( (lookup_flags & 0x10) != 0 )
      {
        if ( scope_id )
          continue;
      }
      else
      {
        for ( scope_entry = scope_stack_top; *scope_entry && scope_id != *scope_entry; scope_entry += 2 )
          ;
        if ( scope_id != *scope_entry )
          continue;
      }
      if ( !lib_strncmp(candidate_symbol->name_prefix_30, initial_symbol->name_prefix_30, symbol_length_limit)
        && candidate_symbol->record_class_14 != 't'
        && candidate_symbol->record_class_14 != 'v'
        && candidate_symbol->record_class_14 != 'x' )
      {
        return candidate_symbol;
      }
    }
  }
  candidate_symbol = initial_symbol;
  while ( 1 )
  {
    next_member_record(&candidate_symbol, &candidate_symbol);
    if ( !candidate_symbol || candidate_symbol->record_class_14 != 'b' )
      break;
    if ( !lib_strncmp(candidate_symbol->name_prefix_30, initial_symbol->name_prefix_30, symbol_length_limit) )
      return candidate_symbol;
  }
  return nullptr;
}
