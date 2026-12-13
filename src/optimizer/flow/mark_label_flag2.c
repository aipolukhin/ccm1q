#include "compiler_abi.h"
int *__cdecl mark_label_flag2(int statement, int block_header);

int *__cdecl mark_label_flag2(int statement, int block_header)
{
  int *result;
  int *action;

  result = **(int ***)(block_header + 16);
  for ( action = result; action; action = (int *)*action )
  {
    result = action;
    if ( *((unsigned char *)action + 21) == 23 )
      break;
    if ( *((unsigned char *)action + 21) == 5 )
    {
      result = (int *)action[6];
      if ( *((unsigned short *)result + 9) )
        break;
    }
    result = (int *)*action;
  }
  if ( action )
  {
    result = action;
    if ( *((unsigned char *)action + 21) == 5 )
    {
      *((unsigned char *)action + 20) |= 2u;
      *(unsigned int *)(statement + 4) |= 0x10000u;
      return (int *)statement;
    }
  }
  return result;
}
