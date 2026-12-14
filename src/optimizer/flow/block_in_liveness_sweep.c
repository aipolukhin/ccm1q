#include "compiler_abi.h"
#include "flow_lists.h"

extern SdsSourceFlowBlock *liveness_sweep_header;
extern SdsLoopRecord *liveness_sweep_block_list;
int block_in_liveness_sweep(const SdsSourceFlowBlock *block)
{
  return liveness_sweep_header == block || list_contains(liveness_sweep_block_list, block);
}
