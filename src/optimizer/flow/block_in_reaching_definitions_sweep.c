#include "compiler_abi.h"

extern int current_flow_block;
int list_contains(unsigned int *membership, int block_address);
extern int active_loop_record;
int block_in_reaching_definitions_sweep(int block_address)
{
  return block_address == current_flow_block || list_contains((unsigned int *)active_loop_record, block_address);
}
