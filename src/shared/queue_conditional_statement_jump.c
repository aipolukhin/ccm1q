#include "expression_operands.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int has_side_effects(int expression);
int expression_has_inline_call(SdsExpression *expression);

/* Attach conditions that require no separate evaluation to the source block. */
void queue_conditional_statement_jump(SdsStatementJumpList *jumps, SdsExpression *condition)
{
  SdsSourceFlowBlock *source = current_block;
  queue_statement_jump(jumps, 0);
  if (!has_side_effects((int)condition) && !expression_has_inline_call(condition)) {
    source->branch_kind = SDS_BRANCH_JUMP_WITH_CONDITION;
    source->branch_expression = copy_expression_tree(condition);
  }
}
