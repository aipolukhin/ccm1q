#include "compiler_abi.h"
int *__cdecl take_pending_flag2(int *block);

int *__cdecl take_pending_flag2(int *block)
{
  int *result;
  int *member;

  result = block;
  if ( (*((unsigned char *)block + 6) & 1) != 0 )
  {
    result = (int *)block[4];
    for ( member = result; member; member = (int *)*member )
    {
      if ( (member[5] & 2) != 0 )
      {
        *((unsigned char *)member + 20) &= ~2u;
        return member;
      }
      result = (int *)*member;
    }
  }
  return result;
}
