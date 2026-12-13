#include "compiler_abi.h"
#include "ir_action_codes.h"
int __cdecl block_has_label_action(int block_address);

int __cdecl block_has_label_action(int block_address)
{
  SdsBasicBlock *block = (SdsBasicBlock *)block_address;
  SdsAction *action;

  for ( action = block->first_action; action && action->kind != SDS_ACTION_SOURCE_LABEL; action = action->next )
    ;
  return action != 0;
}
