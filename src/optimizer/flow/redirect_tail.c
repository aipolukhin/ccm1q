#include "compiler_abi.h"
extern void sub_pred(int, int);
extern int add_predecessors(int, int);
extern int remove_code(int, int);
extern void move_labels(int, int, int, int);
extern void set_jump_target(int, int);
extern void add_predecessor(int, int);
extern int bbc_hascode(int);
int redirect_tail(int block, int merge_action, int branch_block)
{
  int result;
  int old_target;

  if ( *(unsigned char *)(block + 36) == 1 )
  {
    sub_pred(*(unsigned int *)block, block);
  }
  else
  {
    old_target = *(unsigned int *)(block + 40);
    add_predecessors(old_target, -1);
    sub_pred(old_target, block);
  }
  remove_code(block, merge_action);
  move_labels(branch_block, block, merge_action, 0);
  *(unsigned char *)(block + 36) = 2;
  set_jump_target(block, branch_block);
  add_predecessor(branch_block, block);
  bbc_hascode(block);
  result = *(unsigned int *)block;
  *(unsigned int *)(*(unsigned int *)block + 4) |= 0x20000u;
  return result;
}
