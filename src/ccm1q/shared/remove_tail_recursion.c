#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break();
extern int poll_break_counter;
extern void __cdecl set_jump_target(int, int);
extern int __cdecl bbc_hascode(int);
extern int __cdecl opt_recur(int, int, int);
int *__cdecl remove_tail_recursion(int *block_list, int exit_target);

int *__cdecl remove_tail_recursion(int *block_list, int exit_target)
{
  int *result;
  char tree_from_action;
  int exit_tree;
  int tail_action;
  int *flow_block;

  result = block_list;
  for ( flow_block = block_list; flow_block; flow_block = (int *)*flow_block )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    if ( *((unsigned char *)flow_block + 36) == 4 )
    {
      tree_from_action = 0;
      exit_tree = flow_block[12];
      tail_action = flow_block[5];
      if ( !exit_tree )
      {
        for ( tail_action = *(unsigned int *)(tail_action + 4); tail_action && !*(unsigned int *)(tail_action + 12); tail_action = *(unsigned int *)(tail_action + 4) )
          ;
        if ( tail_action && *(unsigned char *)(tail_action + 21) == 1 )
        {
          exit_tree = *(unsigned int *)(tail_action + 24);
          tree_from_action = 1;
        }
      }
      if ( exit_tree && (backend_opcode_class_flags[*(char *)(exit_tree + 10)] & EXPR_CLASS_CALL) != 0 && flow_block != block_list && opt_recur((int)flow_block, tail_action, exit_tree) )
      {
        if ( tree_from_action )
          *(unsigned char *)(tail_action + 21) = 20;
        else
          flow_block[12] = 0;
        *((unsigned char *)flow_block + 36) = 2;
        set_jump_target((int)flow_block, *block_list);
        bbc_hascode((int)flow_block);
      }
      else
      {
        set_jump_target((int)flow_block, exit_target);
        if ( *((unsigned char *)flow_block + 36) == 4 && !flow_block[12] )
          *((unsigned char *)flow_block + 36) = 2;
      }
    }
    else if ( *((unsigned char *)flow_block + 36) == 6 )
    {
      set_jump_target((int)flow_block, exit_target);
    }
    result = (int *)*flow_block;
  }
  return result;
}
