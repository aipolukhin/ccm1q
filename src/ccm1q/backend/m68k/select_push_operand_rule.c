#include "compiler_abi.h"

extern SdsInstructionRule *const push_operand_rules[];
extern unsigned int register_masks[];
extern unsigned int busy_registers;
extern unsigned int scratch_registers_used;
extern unsigned int scratch_registers;
extern unsigned int reserved_registers;
extern unsigned int blocked_registers;
SdsInstructionRule *__cdecl select_push_operand_rule(void);

SdsInstructionRule *__cdecl select_push_operand_rule(void)
{
  /* Jump-table scores indexed by scratch, previously used and currently free. */
  static const unsigned char priority[] = {1, 2, 5, 6, 5, 7, 5, 8};
  SdsInstructionRule *best_rule = 0;
  unsigned int best_priority = 0;
  for (SdsInstructionRule *const *entry = push_operand_rules; *entry; ++entry)
  {
    unsigned int mask = register_masks[(*entry)->opcode_dependent_aux];
    if (!(mask & (reserved_registers | blocked_registers)))
    {
      unsigned int index = ((mask & scratch_registers) != 0) * 4
                         + ((mask & scratch_registers_used) != 0) * 2
                         + ((mask & busy_registers) == 0);
      if (priority[index] > best_priority)
      {
        best_priority = priority[index];
        best_rule = *entry;
      }
    }
  }
  return best_rule;
}
