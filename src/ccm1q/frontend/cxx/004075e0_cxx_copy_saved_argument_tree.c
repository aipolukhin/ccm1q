/* 004075e0 cxx_copy_saved_argument_tree (READ: IDA. Copies a saved default argument and rebinds its symbol leaves to the active parameter records.) */
#include "ccm1q_raw.h"
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int current_block_scope __asm__("DAT_004be878");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_cpysnen[] __asm__("s_cpysnen_004a1788");
extern char backend_opcode_class_flags[28] __asm__("DAT_004bd5a0");
SdsNodeCandidate *__cdecl cxx_copy_saved_argument_tree(_DWORD *saved_expression, SdsNominalRecordCandidate *previous_formals, SdsNominalRecordCandidate **active_formals) __asm__("FUN_004075e0");

SdsNodeCandidate *__cdecl cxx_copy_saved_argument_tree(_DWORD *saved_expression, SdsNominalRecordCandidate *previous_formals, SdsNominalRecordCandidate **active_formals)
{
  int steps_before_decrement;
  int formal_ordinal;
  SdsNominalRecordCandidate *cursor;
  SdsNominalRecordCandidate *saved_formal;
  SdsNodeCandidate *copied_expression;
  int opcode;
  int saved_symbol_address;

  if ( !saved_expression )
    return nullptr;
  copied_expression = backend_copy_expression_node(saved_expression);
  opcode = (char)copied_expression->opcode;
  copied_expression->pending_effects_10 = cxx_copy_saved_argument_tree(saved_expression[4], previous_formals, active_formals);
  if ( (backend_opcode_class_flags[opcode] & 0x10) != 0 )
  {
    if ( opcode == 9 )
    {
      saved_symbol_address = saved_expression[7];
      if ( (*(_DWORD *)(saved_symbol_address + 8) & 0x108) == 0x108 )
      {
        *(_DWORD *)(saved_symbol_address + 44) = current_block_scope;
        if ( previous_formals )
        {
          formal_ordinal = 0;
          cursor = previous_formals;
          while ( 1 )
          {
            saved_formal = *next_parameter_record(&cursor, &cursor);
            if ( saved_formal->record_class_14 == 115 || cursor == (SdsNominalRecordCandidate *)saved_symbol_address )
              break;
            ++formal_ordinal;
          }
          if ( saved_formal->record_class_14 != 115 )
          {
            for ( cursor = *active_formals; ; cursor = cursor->next )
            {
              steps_before_decrement = formal_ordinal--;
              if ( !steps_before_decrement || !cursor )
                break;
            }
            if ( !cursor )
              ccm_template_error(str_cpysnen);
            copied_expression->value_or_left_1c = (unsigned int)cursor;
          }
        }
      }
    }
  }
  else
  {
    copied_expression->value_or_left_1c = cxx_copy_saved_argument_tree(saved_expression[7], previous_formals, active_formals);
    if ( (backend_opcode_class_flags[opcode] & 0x20) == 0 )
    {
      copied_expression->value_hi_or_right_20 = cxx_copy_saved_argument_tree(saved_expression[8], previous_formals, active_formals);
      if ( (backend_opcode_class_flags[opcode] & 0x40) == 0 )
        copied_expression->flags_or_third_24 = cxx_copy_saved_argument_tree(saved_expression[9], previous_formals, active_formals);
    }
  }
  return copied_expression;
}
