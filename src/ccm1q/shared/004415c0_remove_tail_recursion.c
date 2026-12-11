/* 004415c0 remove_tail_recursion (READ: phase "branch folding": a return block whose returned call opt_recur accepts becomes a jump to the first block) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern int __cdecl bbc_hascode(int) __asm__("FUN_0040a4e6");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl opt_recur(int, int, int) __asm__("FUN_0045a9f1");
int *__cdecl remove_tail_recursion(int *block_list, int exit_target) __asm__("FUN_004415c0");

int *__cdecl remove_tail_recursion(int *block_list, int exit_target)
{
  int *result; // eax
  char tree_from_action; // [esp+Ch] [ebp-10h]
  int exit_tree; // [esp+10h] [ebp-Ch]
  int tail_action; // [esp+14h] [ebp-8h]
  int *flow_block; // [esp+18h] [ebp-4h]

  result = block_list;
  for ( flow_block = block_list; flow_block; flow_block = (int *)*flow_block )
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    if ( *((_BYTE *)flow_block + 36) == 4 )
    {
      tree_from_action = 0;
      exit_tree = flow_block[12];
      tail_action = flow_block[5];
      if ( !exit_tree )
      {
        for ( tail_action = *(_DWORD *)(tail_action + 4); tail_action && !*(_DWORD *)(tail_action + 12); tail_action = *(_DWORD *)(tail_action + 4) )
          ;
        if ( tail_action && *(_BYTE *)(tail_action + 21) == 1 )
        {
          exit_tree = *(_DWORD *)(tail_action + 24);
          tree_from_action = 1;
        }
      }
      if ( exit_tree && (backend_opcode_class_flags[*(char *)(exit_tree + 10)] & 2) != 0 && flow_block != block_list && opt_recur((int)flow_block, tail_action, exit_tree) )
      {
        if ( tree_from_action )
          *(_BYTE *)(tail_action + 21) = 20;
        else
          flow_block[12] = 0;
        *((_BYTE *)flow_block + 36) = 2;
        set_jump_target((int)flow_block, *block_list);
        bbc_hascode((int)flow_block);
      }
      else
      {
        set_jump_target((int)flow_block, exit_target);
        if ( *((_BYTE *)flow_block + 36) == 4 && !flow_block[12] )
          *((_BYTE *)flow_block + 36) = 2;
      }
    }
    else if ( *((_BYTE *)flow_block + 36) == 6 )
    {
      set_jump_target((int)flow_block, exit_target);
    }
    result = (int *)*flow_block;
  }
  return result;
}
