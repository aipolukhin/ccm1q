/* 0044f8a6 is_direct_operand_opcode (READ: CONST, REG, SYMBOL, SYMBOL_PCREL (inst materializes those operands)) */
#include "ccm1q_raw.h"
BOOL __cdecl is_direct_operand_opcode(int operand_opcode) __asm__("FUN_0044f8a6");

BOOL __cdecl is_direct_operand_opcode(int operand_opcode)
{
  return operand_opcode == 10 || operand_opcode == 8 || operand_opcode == 12 || operand_opcode == 13;
}
