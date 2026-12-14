/* Close the current block with a jump, recording a deferred target if needed, then
 * begin a new block. */
#include "compiler_abi.h"
#include "flow_blocks.h"

int close_with_labelled_jump(int, int);
int ccm1q_record_existing(int);
void set_jump_target(int, int);
int *allocate_block_part_cell(int *);
int bb_beg(void);
int ccm1q_prepare_record(unsigned int *jump_pair, int label)
{
  unsigned int *new_cell;
  unsigned int *cell;

  if ( label )
    close_with_labelled_jump((int)current_block, label);
  else
    ccm1q_record_existing((int)current_block);
  if ( jump_pair[1] )
  {
    set_jump_target((int)current_block, jump_pair[1]);
  }
  else
  {
    allocate_block_part_cell((int *)&new_cell);
    cell = new_cell;
    *new_cell = *jump_pair;
    cell[1] = (unsigned int)current_block;
    *jump_pair = new_cell;
  }
  return bb_beg();
}
