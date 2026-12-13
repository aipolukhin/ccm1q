#include "compiler_abi.h"
int *__cdecl rebuild_block_items(unsigned int *block);

int *__cdecl rebuild_block_items(unsigned int *block)
{
  int *result;
  int *action_with_item;
  unsigned int *item;
  int *action;

  block[6] = 0;
  block[7] = 0;
  result = (int *)block[4];
  for ( action = result; action; action = (int *)*action )
  {
    action_with_item = action;
    if ( *((unsigned char *)action + 21) == 29 )
    {
      action_with_item = action;
      *((unsigned char *)action + 21) = 20;
      action[3] = 0;
    }
    item = (unsigned int *)action_with_item[3];
    if ( item )
    {
      item[3] = block;
      item[1] = 0;
      item[2] = block[7];
      if ( item[2] )
        *(unsigned int *)(item[2] + 4) = item;
      else
        block[6] = item;
      block[7] = item;
    }
    result = (int *)*action;
  }
  return result;
}
