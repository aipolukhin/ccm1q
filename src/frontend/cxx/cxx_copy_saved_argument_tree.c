/* Copies a saved default argument and rebinds its symbol leaves to the active parameter records. */
#include "expression_operands.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"
#include "compiler_operators.h"

SdsExpression *backend_copy_expression_node(const void *);
SdsSymbol **next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
int ccm_template_error(char *Source);
extern char str_cpysnen[];
SdsExpression *cxx_copy_saved_argument_tree(const SdsExpression *saved_expression, SdsSymbol *previous_formals, SdsSymbol **active_formals)
{
  int steps_before_decrement;
  int formal_ordinal;
  SdsSymbol *cursor;
  SdsSymbol *saved_formal;
  SdsExpression *copied_expression;
  int opcode;
  SdsSymbol *saved_symbol;

  if ( !saved_expression )
    return 0;
  copied_expression = backend_copy_expression_node(saved_expression);
  opcode = (char)copied_expression->opcode;
  copied_expression->effects_before_value = cxx_copy_saved_argument_tree(saved_expression->effects_before_value, previous_formals, active_formals);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) != 0 )
  {
    if ( opcode == EXPR_VARIABLE )
    {
      saved_symbol = (SdsSymbol *)saved_expression->value_or_left;
      if ( (saved_symbol->flags & (SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_SUPPRESS_OUTPUT)) ==
          (SDS_SYMBOL_LOCAL_OBJECT | SDS_SYMBOL_SUPPRESS_OUTPUT) )
      {
        saved_symbol->declaration_block_scope = (unsigned int)current_block_scope;
        if ( previous_formals )
        {
          formal_ordinal = 0;
          cursor = previous_formals;
          while ( 1 )
          {
            saved_formal = *next_parameter_record(&cursor, &cursor);
            if ( saved_formal->record_class == SDS_SYMBOL_FORMAL_END || cursor == saved_symbol )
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
    copied_expression->left_operand = cxx_copy_saved_argument_tree(saved_expression->left_operand, previous_formals, active_formals);
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
    {
      copied_expression->right_operand = cxx_copy_saved_argument_tree(saved_expression->right_operand, previous_formals, active_formals);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
        copied_expression->third_operand = cxx_copy_saved_argument_tree(saved_expression->third_operand, previous_formals, active_formals);
    }
  }
  return copied_expression;
}
