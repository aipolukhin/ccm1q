/* 0042c6c2 cxx_store_default_argument (READ: IDA. Adds or replaces a stored default expression and its paired synthetic scope descriptor.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *, int, int, SdsNominalRecordCandidate *) __asm__("FUN_00432184");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern SdsNominalRecordCandidate *internal_symbol_tail __asm__("DAT_004bc81c");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *, char, int) __asm__("FUN_004291f5");
void *__cdecl cxx_store_default_argument(SdsNominalRecordCandidate *expression_record, SdsNominalRecordCandidate *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count) __asm__("FUN_0042c6c2");

void *__cdecl cxx_store_default_argument(
        SdsNominalRecordCandidate *expression_record,
        SdsNominalRecordCandidate *declaration,
        SdsNameListBlock **expression_blocks,
        SdsNameListBlock **scope_blocks,
        int argument_index,
        int existing_count)
{
  SdsNominalRecordCandidate *next_declaration;
  SdsNominalRecordCandidate *scope_marker;

  scope_marker = nullptr;
  if ( existing_count )
    set_reverse_compiler_list_entry(*expression_blocks, argument_index, existing_count, expression_record);
  else
    append_symbol_to_block_list(expression_record, expression_blocks);
  if ( internal_symbol_tail != declaration )
  {
    while ( 1 )
    {
      next_declaration = declaration->next;
      if ( !next_declaration || next_declaration->record_class_14 != 'r' )
        break;
      while ( (*next_parameter_record(&next_declaration, &next_declaration))->record_class_14 != 's' )
        ;
      declaration = next_declaration;
    }
    if ( next_declaration )
    {
      next_declaration = internal_symbol_tail;
      ccm_create_internal_symbol((_DWORD *)&scope_marker, nullptr, 'r', 0);
      scope_marker->flags_08 |= 8u;
      internal_symbol_tail = next_declaration;
      next_declaration = declaration->next;
      scope_marker->next = next_declaration;
      declaration->next = scope_marker;
      ccm_create_internal_symbol((_DWORD *)&next_declaration, nullptr, 's', 0);
      next_declaration->flags_08 |= 8u;
    }
  }
  if ( existing_count )
    return set_reverse_compiler_list_entry(*scope_blocks, argument_index, existing_count, scope_marker);
  else
    return append_symbol_to_block_list(scope_marker, scope_blocks);
}
