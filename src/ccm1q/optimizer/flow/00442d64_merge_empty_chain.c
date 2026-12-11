/* 00442d64 merge_empty_chain (READ: the chain of empty fall/jump blocks from a block merged into its end: labels moved (move_labels), jumps retargeted (set_jump_target), counts adjusted) */
#include "ccm1q_raw.h"
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern BOOL __cdecl is_empty_jump_block(int) __asm__("FUN_0040a386");
extern BOOL __cdecl is_empty_fall_block(int) __asm__("FUN_0040a40a");
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
extern void __cdecl move_labels(int, int, int, int) __asm__("FUN_0040a65b");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
int __cdecl merge_empty_chain(int start_block) __asm__("FUN_00442d64");

int __cdecl merge_empty_chain(int start_block)
{
  int walk; // [esp+Ch] [ebp-10h]
  int clear_walk; // [esp+Ch] [ebp-10h]
  int chain_end; // [esp+10h] [ebp-Ch]
  int stepped; // [esp+14h] [ebp-8h]
  int old_target; // [esp+18h] [ebp-4h]

  walk = start_block;
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    stepped = 0;
    if ( is_empty_fall_block(walk) && *(_DWORD *)walk )
    {
      *(_DWORD *)(walk + 4) |= 0x100u;
      walk = *(_DWORD *)walk;
      stepped = 1;
    }
    else if ( is_empty_jump_block(walk) )
    {
      *(_DWORD *)(walk + 4) |= 0x100u;
      walk = *(_DWORD *)(walk + 40);
      stepped = 1;
    }
  }
  while ( stepped && (*(_BYTE *)(walk + 5) & 1) == 0 );
  chain_end = walk;
  clear_walk = start_block;
  add_predecessors(start_block, -1);
  move_labels(chain_end, start_block, 0, 0);
  do
  {
    if ( (unsigned int)++poll_break_counter >= 0x32 )
      poll_break();
    *(_DWORD *)(clear_walk + 4) &= ~0x100u;
    if ( is_empty_fall_block(clear_walk) && *(_DWORD *)clear_walk )
    {
      clear_walk = *(_DWORD *)clear_walk;
      move_labels(chain_end, clear_walk, 0, 0);
    }
    else if ( is_empty_jump_block(clear_walk) )
    {
      old_target = *(_DWORD *)(clear_walk + 40);
      add_predecessors(old_target, -1);
      set_jump_target(clear_walk, chain_end);
      clear_walk = old_target;
      move_labels(chain_end, old_target, 0, 0);
    }
  }
  while ( (*(_BYTE *)(clear_walk + 5) & 1) != 0 );
  return chain_end;
}
