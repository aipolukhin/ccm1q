#include "flow_blocks.h"

int close_with_labelled_jump(int jump_block, int label_symbol);
int ccm1q_record_existing(int jump_block);
void set_jump_target(int source, int target);
int bb_beg(void);

/* Close the source block and either attach the target or defer its resolution. */
void queue_statement_jump(SdsStatementJumpList *jumps, int label)
{
  if (label)
    close_with_labelled_jump((int)current_block, label);
  else
    ccm1q_record_existing((int)current_block);

  if (jumps->target)
    set_jump_target((int)current_block, (int)jumps->target);
  else {
    SdsDeferredJump *jump = allocate_block_part_cell();
    jump->next = jumps->pending;
    jump->source = current_block;
    jumps->pending = jump;
  }
  bb_beg();
}
