#include "compiler_abi.h"
#include "compiler_operators.h"
extern unsigned int __cdecl header_is_bit_field(unsigned int *);
extern unsigned int __cdecl header_is_arithmetic(int);
extern unsigned int __cdecl header_is_pointer(unsigned int *);
extern unsigned int __cdecl backend_type_class(unsigned int *);
extern char backend_normalized_opcodes[];
extern int __cdecl backend_clone_expression_form(int, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl make_binary_expression(int, int, int);
extern unsigned int __cdecl backend_convert_expression_type(int, unsigned int *);
extern int __cdecl crunch(int, int, int, int *, int, int *);
int __cdecl split_compound_assignment(int assign_node);

int __cdecl split_compound_assignment(int assign_node)
{
  int right_class;
  int operation_node;
  int plain_opcode;
  unsigned int *left_operand;
  unsigned int left_type[2];
  int node_view;
  int assign_opcode;
  int right_operand;
  int left_clone;
  int right_type_view;

  node_view = assign_node;
  assign_opcode = (char)((const SdsExpression *)assign_node)->opcode;
  if ( (backend_opcode_class_flags[assign_opcode] & EXPR_CLASS_BINARY) == 0 || (backend_opcode_class_flags[assign_opcode] & EXPR_CLASS_ASSIGNMENT) == 0 )
    return 0;
  left_operand = *(unsigned int **)(node_view + 28);
  right_operand = *(unsigned int *)(node_view + 32);
  right_type_view = right_operand;
  if ( (assign_opcode == EXPR_SHIFT_RIGHT_ASSIGN || assign_opcode == EXPR_SHIFT_LEFT_ASSIGN) && !header_is_bit_field(left_operand) )
    return 0;
  if ( !header_is_arithmetic(left_operand) && !header_is_pointer(left_operand) )
    return 0;
  if ( !header_is_arithmetic(right_type_view) )
    return 0;
  right_class = backend_type_class(right_type_view);
  if ( right_class == backend_type_class(left_operand) )
    return 0;
  for ( plain_opcode = 0; plain_opcode < EXPRESSION_OPCODE_COUNT && (plain_opcode == EXPR_MULTIPLY_BYTES || plain_opcode == EXPR_MULTIPLY_WORDS || backend_normalized_opcodes[plain_opcode] != assign_opcode); ++plain_opcode )
    ;
  if ( plain_opcode >= EXPRESSION_OPCODE_COUNT )
    return 0;
  left_clone = backend_clone_expression_form((int)left_operand, 0);
  copy_words8(left_type, left_operand);
  operation_node = make_binary_expression(plain_opcode, left_clone, right_operand);
  right_operand = backend_convert_expression_type(operation_node, left_type);
  node_view = assign_node;
  *(unsigned char *)(assign_node + 10) = 51;
  *(unsigned int *)(node_view + 32) = right_operand;
  crunch(assign_node, 0, 16, 0, 0, 0);
  return 1;
}
