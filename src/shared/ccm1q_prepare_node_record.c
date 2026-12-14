/* Close the current block and attach the condition when it needs no further evaluation. */
#include "compiler_abi.h"
#include "ir_action_codes.h"

int has_side_effects(int expression);
int expression_has_inline_call(SdsExpression *expression);
unsigned short *copy_expression_tree(unsigned int *expression);

extern SdsSourceFlowBlock *current_block;
int ccm1q_prepare_record(unsigned int *jump_pair, int label);

unsigned int ccm1q_prepare_node_record(unsigned int *jump_pair, SdsExpression *condition)
{
  SdsSourceFlowBlock *block = current_block;
  ccm1q_prepare_record(jump_pair, 0);
  unsigned int status = has_side_effects((int)condition);
  if (!status) {
    status = expression_has_inline_call(condition);
    if (!status) {
      block->branch_kind = SDS_BRANCH_JUMP_WITH_CONDITION;
      block->branch_expression = (SdsExpression *)copy_expression_tree((unsigned int *)condition);
      status = (unsigned int)block->branch_expression;
    }
  }
  return status;
}
