#include "compiler_abi.h"
extern int __cdecl bb_aire(int, int);
extern unsigned int *__cdecl unlink_action(int, int *);
void __cdecl move_labels(int dest_block, int source_block, int from_action, int drop_user);

void __cdecl move_labels(int dest_block, int source_block, int from_action, int drop_user)
{
  int label;
  int next_action;
  int *moved_last;
  int action;
  int moved_first;

  if ( dest_block && source_block != dest_block )
  {
    if ( !from_action )
      bb_aire(dest_block, source_block);
    moved_last = 0;
    moved_first = 0;
    if ( from_action )
      action = from_action;
    else
      action = *(unsigned int *)(source_block + 16);
    while ( action )
    {
      next_action = *(unsigned int *)action;
      if ( *(unsigned char *)(action + 21) == 5 )
      {
        unlink_action(source_block, (int *)action);
        *(unsigned int *)action = 0;
        label = *(unsigned int *)(action + 24);
        *(unsigned int *)(label + 8) |= 0x80000u;
        if ( drop_user )
        {
          if ( *(unsigned char *)(label + 20) == 20 )
          {
            *(unsigned int *)(label + 8) |= 8u;
            action = 0;
          }
          else
          {
            *(unsigned short *)(label + 18) = 0;
          }
        }
        if ( action )
        {
          if ( moved_first )
          {
            *moved_last = action;
            *(unsigned int *)(action + 4) = moved_last;
          }
          else
          {
            moved_first = action;
            *(unsigned int *)(action + 4) = 0;
          }
          moved_last = (int *)action;
        }
      }
      action = next_action;
    }
    if ( moved_first )
    {
      if ( *(unsigned int *)(dest_block + 16) )
      {
        *moved_last = *(unsigned int *)(dest_block + 16);
        *(unsigned int *)(*(unsigned int *)(dest_block + 16) + 4) = moved_last;
      }
      else
      {
        *(unsigned int *)(dest_block + 20) = moved_last;
      }
      *(unsigned int *)(dest_block + 16) = moved_first;
    }
  }
}
