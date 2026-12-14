/* Attach the condition to a jump when it needs no further evaluation. */
#include "compiler_abi.h"
#include "ir_action_codes.h"

int has_side_effects(int expression);
int expression_has_inline_call(SdsExpression *expression);
unsigned short *copy_expression_tree(unsigned int *expression);
int ccm1q_record_existing(int block);

SdsSourceFlowBlock *ccm1q_set_node_record(SdsSourceFlowBlock *block, SdsExpression *condition)
{
  if (has_side_effects((int)condition) || expression_has_inline_call(condition)) {
    ccm1q_record_existing((int)block);
  } else {
    block->branch_kind = SDS_BRANCH_JUMP_WITH_CONDITION;
    block->flags |= SDS_BLOCK_ENDED;
    block->deferred_branch_labels = 0;
    block->branch_expression = (SdsExpression *)copy_expression_tree((unsigned int *)condition);
  }
  return block;
}
