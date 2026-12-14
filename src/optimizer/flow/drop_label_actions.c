#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

unsigned int *unlink_action(int, int *);
void drop_label_actions(SdsSourceFlowBlock *block)
{
  SdsSymbol *label_symbol;
  SdsAction *next_action;
  SdsAction *action;

  for (action = block->first_action; action; action = next_action)
  {
    next_action = action->next;
    if ( action->kind == SDS_ACTION_SOURCE_LABEL )
    {
      label_symbol = action->source_label;
      if ( label_symbol->record_class == SDS_SYMBOL_USER_LABEL )
      {
        label_symbol->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
        unlink_action((int)block, (int *)action);
      }
      else
      {
        label_symbol->saved_token_position = 0;
      }
    }
  }
}
