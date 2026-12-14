#include "compiler_abi.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
unsigned int *new_item(int, int);

int add_entry_action(int entry_block)
{
  SdsAction *entry_action;
  SdsAction *output;

  alloc_action(&output);
  entry_action = output;
  output->kind = SDS_ACTION_FUNCTION_ENTRY;
  entry_action->source_statement = (SdsSourceStatement *)new_item(entry_block, (int)output);
  return insert_action_before_tail((SdsBasicBlock *)entry_block, output, 0);
}
