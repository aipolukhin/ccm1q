#include "compiler_abi.h"

void reset_listing_action_state(void);
unsigned int allocate_flow_block(int *);
SdsAction *init_block_tail(int);
int new_block(void)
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
