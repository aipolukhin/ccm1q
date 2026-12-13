#include "compiler_abi.h"
#include "ir_action_codes.h"

int is_code_action(int action_address)
{
  const SdsAction *action = (const SdsAction *)action_address;
  return action->kind >= SDS_ACTION_EXPRESSION && action->kind <= SDS_ACTION_INLINE_ASSEMBLY;
}
