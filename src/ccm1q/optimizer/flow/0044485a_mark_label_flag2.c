/* 0044485a mark_label_flag2 (READ: the first label with a line from a handle flagged 2) */
#include "ccm1q_raw.h"
int *__cdecl mark_label_flag2(int statement, int block_header) __asm__("FUN_0044485a");

int *__cdecl mark_label_flag2(int statement, int block_header)
{
  int *result; // eax
  int *action; // [esp+Ch] [ebp-4h]

  result = **(int ***)(block_header + 16);
  for ( action = result; action; action = (int *)*action )
  {
    result = action;
    if ( *((_BYTE *)action + 21) == 23 )
      break;
    if ( *((_BYTE *)action + 21) == 5 )
    {
      result = (int *)action[6];
      if ( *((_WORD *)result + 9) )
        break;
    }
    result = (int *)*action;
  }
  if ( action )
  {
    result = action;
    if ( *((_BYTE *)action + 21) == 5 )
    {
      *((_BYTE *)action + 20) |= 2u;
      *(_DWORD *)(statement + 4) |= 0x10000u;
      return (int *)statement;
    }
  }
  return result;
}
