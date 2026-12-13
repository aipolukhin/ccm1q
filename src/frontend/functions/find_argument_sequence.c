#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl arguments_include_class_copy(unsigned int);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern unsigned int __cdecl float_classes_allowed(int, int, int);
int __cdecl find_argument_sequence(int expression_address, unsigned char *conflict);

int __cdecl find_argument_sequence(int expression_address, unsigned char *conflict)
{
  SdsExpression *expression = (SdsExpression *)expression_address;
  unsigned char discarded_conflict;
  int left_sequence;
  unsigned char right_conflict;
  int right_sequence;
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
    if ( arguments_include_class_copy(expression->value_or_left) )
      return 0;
    else
      return expression_address;
  }
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) != 0 )
    return find_argument_sequence(expression->value_or_left, conflict);
  if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY) == 0 )
  {
    if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
      return find_argument_sequence(expression->value_or_left, &discarded_conflict);
    return 0;
  }
  left_type_class = backend_type_class(&((SdsExpression *)expression->value_or_left)->type_header);
  right_type_class = backend_type_class(&((SdsExpression *)expression->high_word_or_right)->type_header);
  if ( !float_classes_allowed(opcode, left_type_class, right_type_class) )
    return 0;
  if ( opcode == EXPR_COMMA )
  {
    right_sequence = 0;
    right_conflict = 0;
  }
  else
  {
    right_sequence = find_argument_sequence(expression->high_word_or_right, &right_conflict);
  }
  left_sequence = find_argument_sequence(expression->value_or_left, &left_conflict);
  *conflict = left_conflict | right_conflict;
  if ( !right_sequence && !right_conflict )
    return left_sequence;
  if ( !left_sequence && !left_conflict )
    return right_sequence;
  *conflict = 1;
  return 0;
}
