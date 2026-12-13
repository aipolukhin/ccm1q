#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_block_part_pool;
SdsSourceBinding **__cdecl allocate_binding(SdsSourceBinding **output);

SdsSourceBinding **__cdecl allocate_binding(SdsSourceBinding **output)
{
  SdsSourceBinding *binding;

  *output = (SdsSourceBinding *)bufd_ptrs(ccm1q_ref_block_part_pool, 96);
  binding = *output;
  binding->ordinal_index = -1;
  binding->redirect_binding = 0;
  return output;
}
