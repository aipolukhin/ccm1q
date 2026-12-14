#include "compiler_abi.h"
#include "bitmap.h"

int block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second)
{
  return bv_test(second->dominators, first->dominator_index);
}
