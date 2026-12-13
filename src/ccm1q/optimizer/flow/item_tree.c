#include "compiler_abi.h"
int __cdecl item_tree(int item_address);

int __cdecl item_tree(int item_address)
{
  int block_address;
  int action_address;

  action_address = *(unsigned int *)(item_address + 16);
  if ( !*(unsigned char *)(action_address + 21) )
    return 0;
  if ( *(unsigned char *)(action_address + 21) <= 3u )
    return *(unsigned int *)(action_address + 24);
  if ( *(unsigned char *)(action_address + 21) != 23 )
    return 0;
  block_address = *(unsigned int *)(item_address + 12);
  if ( *(unsigned char *)(block_address + 36) >= 3u && (*(unsigned char *)(block_address + 36) <= 5u || *(unsigned char *)(block_address + 36) == 7) )
    return *(unsigned int *)(block_address + 48);
  else
    return 0;
}
