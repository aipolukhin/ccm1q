#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"

int is_code_action(const SdsAction *action)
{
  return action->kind >= SDS_ACTION_EXPRESSION && action->kind <= SDS_ACTION_INLINE_ASSEMBLY;
}
