#include "compiler_abi.h"
extern unsigned int register_masks[24];
extern int conflict_register_mask;
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int);
extern SdsTypeHeader *codegen_expression_root;
extern void __cdecl ccm_spill_if_conflicting(int, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_tmpreg[];
extern unsigned int ccm_busy_register_mask;
extern unsigned int scratch_registers_used;
int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special);

int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special)
{
  unsigned int claimed_register_mask;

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
