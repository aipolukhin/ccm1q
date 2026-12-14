#include "compiler_abi.h"
#include "ir_actions.h"
#include "options_file.h"
#include "ir_action_codes.h"


SdsAction **alloc_action(SdsAction **output);
unsigned int *new_item(int, int);
SdsAction *init_block_tail(int block)
{
  SdsBasicBlock *owner = (SdsBasicBlock *)block;
  SdsActionContext saved_context;
  SdsAction *output;

  if ( compiler_options.refresh_block_tail_context )
  {
    save_action_context((SdsBasicBlock *)block, &saved_context);
    restore_action_context((SdsBasicBlock *)block, &saved_context);
  }
  alloc_action(&output);
  output->next = 0;
  output->previous = 0;
  output->kind = SDS_ACTION_BLOCK_TAIL;
  output->source_statement = (SdsSourceStatement *)new_item(block, (int)output);
  owner->first_action = output;
  owner->last_action = output;
  return output;
}
