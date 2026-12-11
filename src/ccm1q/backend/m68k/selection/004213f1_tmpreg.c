/* 004213f1 tmpreg (BINARY_TAG: string "tmpreg"; reserves a temporary register, spilling its holder) */
#include "ccm1q_raw.h"
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern int conflict_register_mask __asm__("DAT_004bdc70");
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int) __asm__("FUN_00420edd");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern void __cdecl ccm_spill_if_conflicting(int, int) __asm__("FUN_004211fb");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_tmpreg[] __asm__("s_tmpreg_004a48c8");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern unsigned int scratch_registers_used __asm__("DAT_004bdca4");
int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");

int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special)
{
  unsigned int claimed_register_mask; // [esp+Ch] [ebp-4h]

  claimed_register_mask = register_masks[record->opcode_dependent_aux];
  if ( (claimed_register_mask & ccm_busy_register_mask) != 0 )
  {
    if ( allow_busy_special && record->temporary_selector_or_busy_preserve )
      return 1;
    conflict_register_mask = register_masks[record->opcode_dependent_aux];
    ccm_walk_temporary_register_nodes(
      (int)codegen_expression_root,
      ccm_spill_if_conflicting,
      0);
    if ( (claimed_register_mask & ccm_busy_register_mask) != 0 )
      ccm_template_error(str_tmpreg);
  }
  ccm_busy_register_mask |= claimed_register_mask;
  scratch_registers_used |= claimed_register_mask;
  return 0;
}
