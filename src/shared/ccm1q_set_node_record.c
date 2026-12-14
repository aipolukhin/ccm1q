/* Attach the condition to a jump when it needs no further evaluation. */
#include "compiler_abi.h"
#include "flow_blocks.h"
#include "expression_operands.h"
#include "ir_action_codes.h"

int expression_has_inline_call(SdsExpression *expression);

SdsSourceFlowBlock *ccm1q_set_node_record(SdsSourceFlowBlock *block, SdsExpression *condition)
{
  if (has_side_effects(condition) || expression_has_inline_call(condition)) {
    end_block_with_pending_jump(block);
  } else {
    block->branch_kind = SDS_BRANCH_JUMP_WITH_CONDITION;
    block->flags |= SDS_BLOCK_ENDED;
    block->deferred_branch_labels = 0;
    block->branch_expression = copy_expression_tree((unsigned int *)condition);
  }
  return block;
}
