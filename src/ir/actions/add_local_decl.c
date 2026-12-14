#include "compiler_abi.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);

extern int current_block;
SdsAction *add_local_decl(unsigned int local_symbol)
{
  SdsAction *action;
  SdsAction *output;

  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DECLARE_LOCAL;
  action->payload = local_symbol;
  insert_action_before_tail((SdsBasicBlock *)current_block, output, 0);
  return output;
}
