#include "compiler_abi.h"
#include "flow_lists.h"

extern SdsSourceFlowBlock *current_flow_block;
extern SdsLoopRecord *active_loop_record;
int block_in_reaching_definitions_sweep(const SdsSourceFlowBlock *block)
{
  return block == current_flow_block || list_contains(active_loop_record, block);
}
