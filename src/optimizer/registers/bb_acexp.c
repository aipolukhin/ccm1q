#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "ir_action_codes.h"

SdsEventHandleRecord *get_act_handle(unsigned int event_index);
extern char str_bb_acexp[];
SdsAction **alloc_action(SdsAction **output);
int ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
SdsAction *bb_acexp(unsigned int event_index, SdsExpression *expression, unsigned int sequence);

SdsAction *bb_acexp(
        unsigned int event_index,
        SdsExpression *expression,
        unsigned int sequence)
{
  SdsAction *new_action;
  SdsEventHandleRecord *handle;
  SdsAction *output;
  SdsBasicBlock *owner;

  if ( !expression )
    return 0;
  handle = get_act_handle(event_index);
  if ( !handle )
    report_internal_error(str_bb_acexp);
  owner = handle->owner;
  alloc_action(&output);
  new_action = output;
  output->kind = SDS_ACTION_BIND_TEMPORARY;
  new_action->payload = (unsigned int)expression;
  new_action->sequence_or_payload = sequence;
  ins_action2(owner, handle, output, 0x18u);
  return output;
}
