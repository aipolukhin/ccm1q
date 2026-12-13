#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;
SdsAction **alloc_action(SdsAction **output)
{
  SdsAction *action;

  *output = (SdsAction *)bufd_ptrs(action_part_pool, 44);
  action = *output;
  action->source_statement = 0;
  action->emission_label = 0;
  action->flags = 4;
  return output;
}
