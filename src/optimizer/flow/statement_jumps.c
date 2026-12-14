/* Attach jumps or keep them pending until their destination is known. */
#include "flow_blocks.h"
#include "expression_operands.h"
#include "ir_action_codes.h"

int expression_has_inline_call(SdsExpression *expression);

/* Close the source block and either attach the target or defer its resolution. */
void queue_statement_jump(SdsStatementJumpList *jumps, SdsSymbol *label)
{
  if (label)
    close_with_labelled_jump(current_block, label);
  else
    end_block_with_pending_jump(current_block);

  if (jumps->target)
    set_jump_target(current_block, jumps->target);
  else {
    SdsDeferredJump *jump = allocate_block_part_cell();
    jump->next = jumps->pending;
    jump->source = current_block;
    jumps->pending = jump;
  }
  begin_flow_block();
}

/* Attach conditions that require no separate evaluation to the source block. */
void queue_conditional_statement_jump(SdsStatementJumpList *jumps, SdsExpression *condition)
{
  SdsSourceFlowBlock *source = current_block;
  queue_statement_jump(jumps, 0);
  if (!has_side_effects(condition) && !expression_has_inline_call(condition)) {
    source->branch_kind = SDS_BRANCH_JUMP_WITH_CONDITION;
    source->branch_expression = copy_expression_tree(condition);
  }
}

void patch_jumps(const SdsStatementJumpList *jumps)
{
  for (const SdsDeferredJump *jump = jumps->pending; jump; jump = jump->next)
    set_jump_target(jump->source, jumps->target);
}
