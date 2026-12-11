/* Inverse of is_direct_operand_opcode (0044f8a6), from its code: 1 for CONST, REG,
   SYMBOL, SYMBOL_PCREL (8, 10, 12, 13), 0 for the other opcodes. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_is_direct_operand_opcode(int value, InvValueSet *opcodes)
{
  static const int direct[] = {8, 10, 12, 13};
  opcodes->except = !value, opcodes->count = 4;
  memcpy(opcodes->value, direct, sizeof(direct));
}
