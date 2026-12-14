#include "compiler_abi.h"
#include "ir_actions.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;

char *allocate_action_text(int byte_count)
{
  return (char *)bufd_ptrs(action_part_pool, byte_count);
}
