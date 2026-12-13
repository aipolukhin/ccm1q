/* Close the current block with a jump, recording a deferred target if needed, then
 * begin a new block. */
#include "compiler_abi.h"
extern int __cdecl close_with_labelled_jump(int, int);
extern int current_block;
extern int __cdecl ccm1q_record_existing(int);
extern void __cdecl set_jump_target(int, int);
extern int *__cdecl allocate_block_part_cell(int *);
extern int bb_beg();
int __cdecl ccm1q_prepare_record(unsigned int *jump_pair, int label);

int __cdecl ccm1q_prepare_record(unsigned int *jump_pair, int label)
{
  unsigned int *new_cell;
  unsigned int *cell;

  if ( label )
    close_with_labelled_jump(current_block, label);
  else
    ccm1q_record_existing(current_block);
  if ( jump_pair[1] )
  {
    set_jump_target(current_block, jump_pair[1]);
  }
  else
  {
    allocate_block_part_cell((int *)&new_cell);
    cell = new_cell;
    *new_cell = *jump_pair;
    cell[1] = current_block;
    *jump_pair = new_cell;
  }
  return bb_beg();
}
