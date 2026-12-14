#include "compiler_abi.h"
#include "flow_lists.h"

extern int liveness_sweep_header;
extern int liveness_sweep_block_list;
int block_in_liveness_sweep(const SdsSourceFlowBlock *block)
{
  return (const SdsSourceFlowBlock *)liveness_sweep_header == block || list_contains((const SdsLoopRecord *)liveness_sweep_block_list, block);
}
