/* 00442cfd take_pending_flag2 (READ: the first member with bit 2, cleared) */
#include "ccm1q_raw.h"
int *__cdecl take_pending_flag2(int *block) __asm__("FUN_00442cfd");

int *__cdecl take_pending_flag2(int *block)
{
  int *result; // eax
  int *member; // [esp+Ch] [ebp-4h]

  result = block;
  if ( (*((_BYTE *)block + 6) & 1) != 0 )
  {
    result = (int *)block[4];
    for ( member = result; member; member = (int *)*member )
    {
      if ( (member[5] & 2) != 0 )
      {
        *((_BYTE *)member + 20) &= ~2u;
        return member;
      }
      result = (int *)*member;
    }
  }
  return result;
}
