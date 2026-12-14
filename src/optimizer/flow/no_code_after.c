#include "compiler_abi.h"
#include "flow_blocks.h"

int no_code_after(const SdsAction *action)
{
  while ( action && !is_code_action(action) )
    action = action->next;
  return action == 0;
}
