/* CONST, REG, SYMBOL, SYMBOL_PCREL (inst materializes those operands) */
#include "compiler_abi.h"
#include "compiler_operators.h"
int __cdecl is_direct_operand_opcode(int operand_opcode);

int __cdecl is_direct_operand_opcode(int operand_opcode)
{
  return operand_opcode == EXPR_REGISTER || operand_opcode == EXPR_CONSTANT || operand_opcode == EXPR_SYMBOL || operand_opcode == EXPR_PC_RELATIVE_SYMBOL;
}
