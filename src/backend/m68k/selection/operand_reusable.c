#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl find_register_node(int, int);
extern int __cdecl expression_has_indirection(int);
int __cdecl operand_reusable(int expression);

int __cdecl operand_reusable(int expression)
{
  int left_operand;
  int right_operand;
  int left_opcode;

  right_operand = *(unsigned int *)(expression + 32);
  left_operand = *(unsigned int *)(expression + 28);
  left_opcode = (char)((const SdsExpression *)left_operand)->opcode;
  if ( left_opcode == EXPR_REGISTER && (*(unsigned int *)(left_operand + 28) == -1 || !find_register_node(right_operand, *(unsigned int *)(left_operand + 28))) )
    return 1;
  return left_opcode == EXPR_INDIRECTION && !expression_has_indirection(right_operand);
}
