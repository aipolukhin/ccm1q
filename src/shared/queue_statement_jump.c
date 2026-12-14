#include "flow_blocks.h"


/* Close the source block and either attach the target or defer its resolution. */
void queue_statement_jump(SdsStatementJumpList *jumps, int label)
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
