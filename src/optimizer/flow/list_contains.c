#include "compiler_abi.h"
#include "flow_lists.h"

int list_contains(const SdsLoopRecord *loop, const SdsSourceFlowBlock *block)
{
  for (const SdsLoopRecord *parent = block->innermost_loop; parent; parent = parent->parent) {
    if (parent == loop)
      return 1;
  }
  return 0;
}
