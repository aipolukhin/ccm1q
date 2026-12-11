/* 0040a65b move_labels (READ: a2's label actions from a3 (or all, its jump labels first by bb_aire) to a1's head in order; a4: user labels (class 20) dropped) */
#include "ccm1q_raw.h"
extern BOOL __cdecl bb_aire(int, int) __asm__("FUN_0040a5d3");
extern _DWORD *__cdecl unlink_action(int, int *) __asm__("FUN_0040a7de");
void __cdecl move_labels(int dest_block, int source_block, int from_action, int drop_user) __asm__("FUN_0040a65b");

void __cdecl move_labels(int dest_block, int source_block, int from_action, int drop_user)
{
  int label; // [esp+Ch] [ebp-14h]
  int next_action; // [esp+10h] [ebp-10h]
  int *moved_last; // [esp+14h] [ebp-Ch]
  int action; // [esp+18h] [ebp-8h]
  int moved_first; // [esp+1Ch] [ebp-4h]

  if ( dest_block && source_block != dest_block )
  {
    if ( !from_action )
      bb_aire(dest_block, source_block);
    moved_last = nullptr;
    moved_first = 0;
    if ( from_action )
      action = from_action;
    else
      action = *(_DWORD *)(source_block + 16);
    while ( action )
    {
      next_action = *(_DWORD *)action;
      if ( *(_BYTE *)(action + 21) == 5 )
      {
        unlink_action(source_block, (int *)action);
        *(_DWORD *)action = 0;
        label = *(_DWORD *)(action + 24);
        *(_DWORD *)(label + 8) |= 0x80000u;
        if ( drop_user )
        {
          if ( *(_BYTE *)(label + 20) == 20 )
          {
            *(_DWORD *)(label + 8) |= 8u;
            action = 0;
          }
          else
          {
            *(_WORD *)(label + 18) = 0;
          }
        }
        if ( action )
        {
          if ( moved_first )
          {
            *moved_last = action;
            *(_DWORD *)(action + 4) = moved_last;
          }
          else
          {
            moved_first = action;
            *(_DWORD *)(action + 4) = 0;
          }
          moved_last = (int *)action;
        }
      }
      action = next_action;
    }
    if ( moved_first )
    {
      if ( *(_DWORD *)(dest_block + 16) )
      {
        *moved_last = *(_DWORD *)(dest_block + 16);
        *(_DWORD *)(*(_DWORD *)(dest_block + 16) + 4) = moved_last;
      }
      else
      {
        *(_DWORD *)(dest_block + 20) = moved_last;
      }
      *(_DWORD *)(dest_block + 16) = moved_first;
    }
  }
}
