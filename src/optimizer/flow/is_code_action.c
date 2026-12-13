#include "compiler_abi.h"
#include "ir_action_codes.h"
int __cdecl is_code_action(int action_address);

int __cdecl is_code_action(int action_address)
{
  const SdsAction *action = (const SdsAction *)action_address;
  return action->kind >= SDS_ACTION_EXPRESSION && action->kind <= SDS_ACTION_INLINE_ASSEMBLY;
}
