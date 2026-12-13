#include "compiler_abi.h"
extern void reset_listing_action_state();
extern unsigned int __cdecl allocate_flow_block(int *);
extern SdsAction *__cdecl init_block_tail(int);
int new_block();

int new_block()
{
  int block;
  int allocated_block;

  reset_listing_action_state();
  allocate_flow_block(&allocated_block);
  block = allocated_block;
  *(unsigned int *)(allocated_block + 8) = 0;
  *(unsigned int *)(block + 12) = 0;
  *(unsigned char *)(block + 36) = 1;
  *(unsigned int *)(block + 4) = 0;
  *(unsigned int *)block = 0;
  *(unsigned int *)(block + 40) = 0;
  init_block_tail(allocated_block);
  *(unsigned int *)(block + 24) = 0;
  *(unsigned int *)(block + 28) = 0;
  return allocated_block;
}
