#include "compiler_abi.h"
#include "expression_splitting.h"
#include "type_queries.h"
#include "compiler_operators.h"

SdsExpression *find_argument_sequence(SdsExpression *expression, unsigned char *conflict)
{
  unsigned char discarded_conflict;
  SdsExpression *left_sequence;
  unsigned char right_conflict;
  SdsExpression *right_sequence;
  unsigned char left_conflict;
  int right_type_class;
  int left_type_class;
  int opcode;

  *conflict = 0;
  if ( !expression )
    return 0;
  opcode = (signed char)expression->opcode;
  if ( opcode == EXPR_CALL_WITH_ARGUMENTS )
  {
    if ( arguments_include_class_copy(expression->left_operand) )
      return 0;
    else
      return expression;
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 )
    return find_argument_sequence(expression->left_operand, conflict);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
  {
    if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
      return find_argument_sequence(expression->left_operand, &discarded_conflict);
    return 0;
  }
  left_type_class = backend_type_class(&(expression->left_operand)->type_header);
  right_type_class = backend_type_class(&(expression->right_operand)->type_header);
  if ( !float_classes_allowed(left_type_class, right_type_class) )
    return 0;
  if ( opcode == EXPR_COMMA )
  {
    right_sequence = 0;
    right_conflict = 0;
  }
  else
  {
    right_sequence = find_argument_sequence(expression->right_operand, &right_conflict);
  }
  left_sequence = find_argument_sequence(expression->left_operand, &left_conflict);
  *conflict = left_conflict | right_conflict;
  if ( !right_sequence && !right_conflict )
    return left_sequence;
  if ( !left_sequence && !left_conflict )
    return right_sequence;
  *conflict = 1;
  return 0;
}
