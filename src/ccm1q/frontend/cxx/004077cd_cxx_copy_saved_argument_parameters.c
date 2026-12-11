/* 004077cd cxx_copy_saved_argument_parameters (READ: IDA. Recreates the saved parameter symbols in the active scope and queues their required destruction.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern int current_block_scope __asm__("DAT_004be878");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *cxx_expression_destructor_records __asm__("DAT_004bd6d8");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeaderCandidate *input_type) __asm__("FUN_0043a8b0");
int __cdecl cxx_copy_saved_argument_parameters(SdsNominalRecordCandidate *saved_formals) __asm__("FUN_004077cd");

int __cdecl cxx_copy_saved_argument_parameters(SdsNominalRecordCandidate *saved_formals)
{
  SdsNominalRecordCandidate *symbol;
  int previous_symbol_tail;
  SdsNominalRecordCandidate *copied_parameter;
  SdsNominalRecordCandidate *cursor;

  if ( !saved_formals )
    return 0;
  cursor = saved_formals;
  previous_symbol_tail = internal_symbol_tail;
  while ( 1 )
  {
    copied_parameter = *next_parameter_record(&cursor, &cursor);
    if ( copied_parameter->record_class_14 == 115 )
      break;
    ccm_create_internal_symbol((int *)&symbol, copied_parameter->name_prefix_30, 96, 0);
    copied_parameter = symbol;
    symbol->flags_08 = 328;
    copied_parameter->flags_08 |= cursor->flags_08 & 0x8400402;
    copy_words8(&copied_parameter->type_header_18.kind_qualifiers, &cursor->type_header_18.kind_qualifiers);
    copied_parameter->declaration_block_scope_2c = current_block_scope;
    if ( (copied_parameter->flags_08 & 2) != 0 && (copied_parameter->flags_08 & 0x8000000) == 0 )
    {
      if ( cxx_type_needs_destruction(&copied_parameter->type_header_18) )
      {
        append_symbol_to_block_list(symbol, &cxx_expression_destructor_records);
        ++cxx_temporaries_pending;
      }
    }
  }
  return previous_symbol_tail;
}
