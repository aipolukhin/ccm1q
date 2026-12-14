#include "compiler_abi.h"
#include "compiler_operators.h"

int tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern int registers_taken;
extern unsigned int register_masks[24];
void ccm_release_tree_registers(int);
int claim_reused_register(int claimed_node, short claimed_register, int keep_registers)
{
  SdsInstructionRule register_rule;
  SdsExpression *node = (SdsExpression *)claimed_node;

  if ( !keep_registers )
  {
    if ( (registers_taken & register_masks[claimed_register]) != register_masks[claimed_register] )
    {
      register_rule.node_opcode = EXPR_REGISTER;
      register_rule.opcode_dependent_aux = claimed_register;
      tmpreg(&register_rule, 0);
    }
    ccm_release_tree_registers(claimed_node);
  }
  node->opcode = EXPR_REGISTER;
  node->register_id = claimed_register;
  return claimed_register;
}
