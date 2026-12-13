#include "compiler_abi.h"
extern int __cdecl bv_test(unsigned int *, unsigned int);
int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);

int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second)
{
  return bv_test(&second->dominators->next, first->dominator_index);
}
