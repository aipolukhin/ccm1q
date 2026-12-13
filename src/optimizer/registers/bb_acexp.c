#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_acexp[];
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
SdsAction *__cdecl bb_acexp(unsigned int event_index, SdsExpression *expression, unsigned int sequence);

SdsAction *__cdecl bb_acexp(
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
    ccm_template_error(str_bb_acexp);
  owner = handle->owner;
  alloc_action(&output);
  new_action = output;
  output->kind = SDS_ACTION_BIND_TEMPORARY;
  new_action->payload = (unsigned int)expression;
  new_action->sequence_or_payload = sequence;
  ins_action2(owner, handle, output, 0x18u);
  return output;
}
