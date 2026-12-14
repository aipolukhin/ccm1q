#include "compiler_abi.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);

int add_entry_action(SdsBasicBlock *entry_block)
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_FUNCTION_ENTRY;
  output->source_statement = new_item((SdsSourceFlowBlock *)entry_block, output);
  return insert_action_before_tail(entry_block, output, 0);
}
