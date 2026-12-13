#include "compiler_abi.h"
#include "flow_labels.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

int bb_aire(int destination, int source);
unsigned int *unlink_action(int block, int *action);

void move_labels(SdsSourceFlowBlock *destination, SdsSourceFlowBlock *source,
                 SdsAction *from_action, int drop_user_labels)
{
  if ( !destination || source == destination )
    return;
  if ( !from_action )
    bb_aire((int)destination, (int)source);

  SdsAction *moved_head = 0;
  SdsAction *moved_tail = 0;
  SdsAction *action = from_action ? from_action : source->first_action;
  while ( action )
  {
    SdsAction *next = action->next;
    if ( action->kind == SDS_ACTION_SOURCE_LABEL )
    {
      unlink_action((int)source, (int *)action);
      action->next = 0;
      SdsSymbol *label = action->source_label;
      label->flags |= SDS_SOURCE_LABEL_MOVED;
      if ( drop_user_labels )
      {
        if ( label->record_class == SDS_SYMBOL_USER_LABEL )
        {
          label->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
          action = next;
          continue;
        }
        label->label_source_position = 0;
      }
      action->previous = moved_tail;
      if ( moved_tail )
        moved_tail->next = action;
      else
        moved_head = action;
      moved_tail = action;
    }
    action = next;
  }
  if ( moved_head )
  {
    if ( destination->first_action )
    {
      moved_tail->next = destination->first_action;
      destination->first_action->previous = moved_tail;
    }
    else
    {
      destination->last_action = moved_tail;
    }
    destination->first_action = moved_head;
  }
}
