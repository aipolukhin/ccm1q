#include "compiler_abi.h"
extern int current_flow_block_address;
extern int list_contains(unsigned int *membership, int block_address);
extern int active_loop_membership_address;
int block_in_reaching_definitions_sweep(int block_address)
{
  return block_address == current_flow_block_address || list_contains((unsigned int *)active_loop_membership_address, block_address);
}
