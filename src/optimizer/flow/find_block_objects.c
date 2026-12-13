#include "compiler_abi.h"
extern int __cdecl find_obj_an(int, int);
int __cdecl find_block_objects(int objects_block);

int __cdecl find_block_objects(int objects_block)
{
  int result;
  int block_action;

  result = *(unsigned int *)(objects_block + 16);
  for ( block_action = result; block_action; block_action = *(unsigned int *)block_action )
  {
    if ( *(unsigned char *)(block_action + 21) != 30 )
    {
      if ( *(unsigned int *)(block_action + 12) )
        find_obj_an(objects_block, block_action);
    }
    result = *(unsigned int *)block_action;
  }
  return result;
}
