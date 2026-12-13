#include "compiler_abi.h"
#include "flow_labels.h"

int poll_break(void);
extern int poll_break_counter;
int is_empty_jump_block(int);
int is_empty_fall_block(int);
int add_predecessors(int, int);
void set_jump_target(int, int);
int merge_empty_chain(int start_block)
{
  int walk;
  int clear_walk;
  int chain_end;
  int stepped;
  int old_target;

  walk = start_block;
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    stepped = 0;
    if ( is_empty_fall_block(walk) && *(unsigned int *)walk )
    {
      *(unsigned int *)(walk + 4) |= 0x100u;
      walk = *(unsigned int *)walk;
      stepped = 1;
    }
    else if ( is_empty_jump_block(walk) )
    {
      *(unsigned int *)(walk + 4) |= 0x100u;
      walk = *(unsigned int *)(walk + 40);
      stepped = 1;
    }
  }
  while ( stepped && (*(unsigned char *)(walk + 5) & 1) == 0 );
  chain_end = walk;
  clear_walk = start_block;
  add_predecessors(start_block, -1);
  move_labels((SdsSourceFlowBlock *)chain_end, (SdsSourceFlowBlock *)start_block, 0, 0);
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    *(unsigned int *)(clear_walk + 4) &= ~0x100u;
    if ( is_empty_fall_block(clear_walk) && *(unsigned int *)clear_walk )
    {
      clear_walk = *(unsigned int *)clear_walk;
      move_labels((SdsSourceFlowBlock *)chain_end, (SdsSourceFlowBlock *)clear_walk, 0, 0);
    }
    else if ( is_empty_jump_block(clear_walk) )
    {
      old_target = *(unsigned int *)(clear_walk + 40);
      add_predecessors(old_target, -1);
      set_jump_target(clear_walk, chain_end);
      clear_walk = old_target;
      move_labels((SdsSourceFlowBlock *)chain_end, (SdsSourceFlowBlock *)old_target, 0, 0);
    }
  }
  while ( (*(unsigned char *)(clear_walk + 5) & 1) != 0 );
  return chain_end;
}
