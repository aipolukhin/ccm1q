#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

unsigned int *unlink_action(int, int *);
int drop_label_actions(int block_address)
{
  SdsSourceFlowBlock *block = (SdsSourceFlowBlock *)block_address;
  SdsAction *result;
  SdsSymbol *label_symbol;
  SdsAction *next_action;
  SdsAction *action;

  result = block->first_action;
  for ( action = result; action; action = next_action )
  {
    next_action = action->next;
    if ( action->kind == SDS_ACTION_SOURCE_LABEL )
    {
      label_symbol = action->source_label;
      if ( label_symbol->record_class == SDS_SYMBOL_USER_LABEL )
      {
        label_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
        unlink_action(block_address, (int *)action);
      }
      else
      {
        label_symbol->saved_token_position = 0;
      }
    }
    result = next_action;
  }
  return (int)result;
}
