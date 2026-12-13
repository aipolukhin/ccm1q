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
  SdsExpression *node = (SdsExpression *)claimed_node;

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
  node->opcode = EXPR_REGISTER;
  node->value_or_left = claimed_register;
  return claimed_register;
}
