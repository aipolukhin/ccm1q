#include "compiler_abi.h"
#include "flow_lists.h"

extern int current_flow_block;
extern int active_loop_record;
int block_in_reaching_definitions_sweep(const SdsSourceFlowBlock *block)
{
  return block == (const SdsSourceFlowBlock *)current_flow_block || list_contains((const SdsLoopRecord *)active_loop_record, block);
}
