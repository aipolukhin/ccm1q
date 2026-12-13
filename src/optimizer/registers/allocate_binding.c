#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *block_part_pool;
SdsSourceBinding **allocate_binding(SdsSourceBinding **output)
{
  SdsSourceBinding *binding;

  *output = (SdsSourceBinding *)bufd_ptrs(block_part_pool, 96);
  binding = *output;
  binding->ordinal_index = -1;
  binding->redirect_binding = 0;
  return output;
}
