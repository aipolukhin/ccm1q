/* 004851e0 claim_reused_register (READ: the node made the register node (10) of a2: unless a3, its tree registers released and a2 taken (tmpreg) when not already taken) */
#include "ccm1q_raw.h"
extern int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");
extern int registers_taken __asm__("DAT_004bdc24");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
int __cdecl claim_reused_register(int claimed_node, __int16 claimed_register, int keep_registers) __asm__("FUN_004851e0");

int __cdecl claim_reused_register(int claimed_node, __int16 claimed_register, int keep_registers)
{
  SDSRuleCandidate register_rule; // [esp+Ch] [ebp-18h] BYREF

  if ( !keep_registers )
  {
    if ( (registers_taken & register_masks[claimed_register]) != register_masks[claimed_register] )
    {
      register_rule.node_opcode = 10;
      register_rule.opcode_dependent_aux = claimed_register;
      tmpreg((SdsRuleCandidate *)&register_rule, 0);
    }
    ccm_release_tree_registers(claimed_node);
  }
  register_rule.field_14_unknown = claimed_node;
  *(_BYTE *)(claimed_node + 10) = 10;
  *(_DWORD *)(register_rule.field_14_unknown + 28) = claimed_register;
  return claimed_register;
}
