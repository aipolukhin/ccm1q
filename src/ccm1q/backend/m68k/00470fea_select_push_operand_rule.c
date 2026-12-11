/* 00470fea BINARY: choose a rule for lowering the operand of a push. */
#include "ccm1q_raw.h"

extern SdsRuleCandidate *const push_operand_rules[] __asm__("PTR_DAT_004acf78");
extern unsigned int register_masks[] __asm__("DAT_004bc490");
extern unsigned int busy_registers __asm__("DAT_004bdc48");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
extern unsigned int scratch_registers __asm__("DAT_004bc780");
extern unsigned int reserved_registers __asm__("DAT_004bc47c");
extern unsigned int blocked_registers __asm__("DAT_004bdc24");
SdsRuleCandidate *__cdecl select_push_operand_rule(void) __asm__("FUN_00470fea");

SdsRuleCandidate *__cdecl select_push_operand_rule(void)
{
  /* Jump-table scores indexed by scratch, previously used and currently free. */
  static const unsigned char priority[] = {1, 2, 5, 6, 5, 7, 5, 8};
  SdsRuleCandidate *best_rule = nullptr;
  unsigned int best_priority = 0;
  for (SdsRuleCandidate *const *entry = push_operand_rules; *entry; ++entry)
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
