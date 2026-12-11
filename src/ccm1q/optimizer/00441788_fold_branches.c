/* 00441788 fold_branches (BINARY_TAG: phase "branch folding"; also analyze_flow after dead code) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl number_blocks(_DWORD *) __asm__("FUN_00442fba");
extern int unreachable_last_line __asm__("DAT_004b85dc");
extern int unreachable_first_line __asm__("DAT_004b85d8");
extern _DWORD __cdecl opt_fold(_DWORD *, int, int) __asm__("FUN_00441ae0");
extern char opt_2d __asm__("DAT_004be66d");
extern BOOL __cdecl bb_aire(int a1, int a2) __asm__("FUN_0040a5d3");
extern _DWORD __cdecl no_code_after(int *) __asm__("FUN_00442f17");
extern BOOL __cdecl block_ends_in_jump(int a1) __asm__("FUN_0040a31f");
extern int warn_unreachable_code(void) __asm__("FUN_00441a1d");
extern _DWORD __cdecl opt_tail(_DWORD *) __asm__("FUN_0047d3a0");
extern _DWORD *__cdecl rebuild_items(_DWORD *a1) __asm__("FUN_0040b07e");
int __cdecl fold_branches(_DWORD *first_block, int fold_mode, int tail_pass) __asm__("FUN_00441788");

int __cdecl fold_branches(_DWORD *first_block, int fold_mode, int tail_pass)
{
  int *next_action; // [esp+Ch] [ebp-1Ch]
  _DWORD *previous_action; // [esp+10h] [ebp-18h]
  int *label_action; // [esp+14h] [ebp-14h]
  _DWORD *jump_block; // [esp+18h] [ebp-10h]
  int tail_changed; // [esp+1Ch] [ebp-Ch]
  int jump_target; // [esp+20h] [ebp-8h]
  int any_changes; // [esp+24h] [ebp-4h]
  int tail_fold_changes; // [esp+24h] [ebp-4h]
  int jump_fold_changes; // [esp+24h] [ebp-4h]

  any_changes = 0;
  do
  {
    tail_changed = 0;
    number_blocks(first_block);
    unreachable_last_line = 0;
    unreachable_first_line = 0;
    if ( !fold_mode )
      any_changes |= opt_fold(first_block, opt_2d == 0 ? 0 : 0x2001, 0);
    tail_fold_changes = opt_fold(first_block, 4096, fold_mode) | any_changes;
    jump_fold_changes = opt_fold(first_block, 1586, fold_mode) | tail_fold_changes;
    if ( !fold_mode )
    {
      for ( jump_block = first_block; jump_block; jump_block = (_DWORD *)*jump_block )
      {
        if ( block_ends_in_jump((int)jump_block) )
        {
          jump_target = jump_block[10];
          bb_aire(jump_target, (int)jump_block);
          if ( jump_block != (_DWORD *)jump_target )
          {
LABEL_10:
            previous_action = nullptr;
            for ( label_action = (int *)jump_block[4]; label_action; label_action = (int *)*label_action )
            {
              if ( *((_BYTE *)label_action + 21) == 5 && *(_BYTE *)(label_action[6] + 20) == 20 && no_code_after(label_action) )
              {
                next_action = (int *)*label_action;
                if ( previous_action )
                  *previous_action = next_action;
                else
                  jump_block[4] = next_action;
                if ( next_action )
                  next_action[1] = (int)previous_action;
                else
                  jump_block[5] = previous_action;
                *label_action = *(_DWORD *)(jump_target + 16);
                label_action[1] = 0;
                if ( *(_DWORD *)(jump_target + 16) )
                  *(_DWORD *)(*(_DWORD *)(jump_target + 16) + 4) = label_action;
                else
                  *(_DWORD *)(jump_target + 20) = label_action;
                *(_DWORD *)(jump_target + 16) = label_action;
                goto LABEL_10;
              }
              previous_action = label_action;
            }
          }
        }
      }
    }
    any_changes = opt_fold(first_block, (opt_2d == 0 ? 0 : 0x4000) | 0x1B9CE, fold_mode) | jump_fold_changes;
    if ( unreachable_last_line )
      warn_unreachable_code();
    if ( tail_pass && opt_tail(first_block) )
    {
      any_changes |= 1u;
      tail_changed = 1;
      fold_mode |= 1u;
    }
  }
  while ( tail_changed );
  rebuild_items(first_block);
  return any_changes;
}
