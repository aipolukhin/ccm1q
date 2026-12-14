#include "compiler_abi.h"
#include "ir_action_codes.h"

int *take_pending_flag2(int *block)
{
  int *result;
  SdsBasicBlock *source = (SdsBasicBlock *)block;
  SdsAction *action;

  result = block;
  if ( (source->flags & SDS_BLOCK_FOLDED_EXIT) != 0 )
  {
    result = (int *)source->first_action;
    for ( action = source->first_action; action; action = action->next )
    {
      if ( (action->flags & SDS_ACTION_FOLD) != 0 )
      {
        action->flags &= ~SDS_ACTION_FOLD;
        return (int *)action;
      }
      result = (int *)action->next;
    }
  }
  return result;
}
