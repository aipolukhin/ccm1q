#include "compiler_abi.h"

int bv_test(unsigned int *, unsigned int);
int block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second)
{
  return bv_test(&second->dominators->next, first->dominator_index);
}
