#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern int registers_taken;
extern unsigned int register_masks[24];
extern void __cdecl ccm_release_tree_registers(int);
int __cdecl claim_reused_register(int claimed_node, short claimed_register, int keep_registers);

int __cdecl claim_reused_register(int claimed_node, short claimed_register, int keep_registers)
{
  SdsInstructionRuleView register_rule;

  if ( !keep_registers )
  {
    if ( (registers_taken & register_masks[claimed_register]) != register_masks[claimed_register] )
    {
      register_rule.node_opcode = EXPR_REGISTER;
      register_rule.opcode_dependent_aux = claimed_register;
      tmpreg((SdsInstructionRule *)&register_rule, 0);
    }
    ccm_release_tree_registers(claimed_node);
  }
  register_rule.field_14_unknown = claimed_node;
  *(unsigned char *)(claimed_node + 10) = 10;
  *(unsigned int *)(register_rule.field_14_unknown + 28) = claimed_register;
  return claimed_register;
}
