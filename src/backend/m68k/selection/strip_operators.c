#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "record_copy.h"
#include "m68k_selection.h"
#include "compiler_operators.h"

extern char str_noside[];
void strip_operators(SdsExpression *expression)
{
  SdsTypeHeader saved_type;
  int opcode;

  if ( expression )
  {
    while ( 1 )
    {
      opcode = (char)expression->opcode;
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CALL) != 0 )
        report_internal_error(str_noside);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_CHANGES_OPERAND) == 0 && opcode != EXPR_DECREMENT_IN_PLACE && opcode != EXPR_INCREMENT_IN_PLACE )
        break;
      if ( opcode == EXPR_DECREMENT_IN_PLACE )
      {
        expression->opcode = EXPR_ADD;
        SdsExpression *constant = expression->right_operand;
        constant->constant_word = -constant->constant_word;
      }
      else
      {
        copy_type_header(&saved_type, &expression->type_header);
        copy_expression_record(expression, expression->left_operand);
        copy_type_header(&expression->type_header, &saved_type);
      }
    }
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      strip_operators(expression->left_operand);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
      {
        strip_operators(expression->right_operand);
        if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
          strip_operators(expression->third_operand);
      }
    }
  }
}
