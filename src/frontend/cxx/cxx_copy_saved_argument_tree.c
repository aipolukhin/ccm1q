/* Copies a saved default argument and rebinds its symbol leaves to the active parameter records. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "compiler_operators.h"
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int current_block_scope;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl ccm_template_error(char *Source);
extern char str_cpysnen[];
SdsExpression *__cdecl cxx_copy_saved_argument_tree(unsigned int *saved_expression, SdsSymbol *previous_formals, SdsSymbol **active_formals);

SdsExpression *__cdecl cxx_copy_saved_argument_tree(unsigned int *saved_expression, SdsSymbol *previous_formals, SdsSymbol **active_formals)
{
  int steps_before_decrement;
  int formal_ordinal;
  SdsSymbol *cursor;
  SdsSymbol *saved_formal;
  SdsExpression *copied_expression;
  int opcode;
  int saved_symbol_address;

  if ( !saved_expression )
    return 0;
  copied_expression = backend_copy_expression_node(saved_expression);
  opcode = (char)copied_expression->opcode;
  copied_expression->pending_effects = cxx_copy_saved_argument_tree(saved_expression[4], previous_formals, active_formals);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
  {
    if ( opcode == EXPR_VARIABLE )
    {
      saved_symbol_address = saved_expression[7];
      if ( (*(unsigned int *)(saved_symbol_address + 8) & 0x108) == 0x108 )
      {
        *(unsigned int *)(saved_symbol_address + 44) = current_block_scope;
        if ( previous_formals )
        {
          formal_ordinal = 0;
          cursor = previous_formals;
          while ( 1 )
          {
            saved_formal = *next_parameter_record(&cursor, &cursor);
            if ( saved_formal->record_class == SDS_SYMBOL_FORMAL_END || cursor == (SdsSymbol *)saved_symbol_address )
              break;
            ++formal_ordinal;
          }
          if ( saved_formal->record_class != SDS_SYMBOL_FORMAL_END )
          {
            for ( cursor = *active_formals; ; cursor = cursor->next )
            {
              steps_before_decrement = formal_ordinal--;
              if ( !steps_before_decrement || !cursor )
                break;
            }
            if ( !cursor )
              ccm_template_error(str_cpysnen);
            copied_expression->value_or_left = (unsigned int)cursor;
          }
        }
      }
    }
  }
  else
  {
    copied_expression->value_or_left = cxx_copy_saved_argument_tree(saved_expression[7], previous_formals, active_formals);
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    {
      copied_expression->high_word_or_right = cxx_copy_saved_argument_tree(saved_expression[8], previous_formals, active_formals);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
        copied_expression->flags_or_third = cxx_copy_saved_argument_tree(saved_expression[9], previous_formals, active_formals);
    }
  }
  return copied_expression;
}
