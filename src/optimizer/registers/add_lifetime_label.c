#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
SdsEventHandleRecord *get_act_handle(unsigned int event_index);
int ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
SdsAction *add_home_reg_at(SdsBasicBlock *owner, SdsEventHandleRecord *handle, unsigned int home_register, char *name);
SdsAction *add_home_frame_at(SdsBasicBlock *owner, SdsEventHandleRecord *handle, unsigned int frame_offset, char *name);
SdsAction *add_home_dead_at(SdsBasicBlock *owner, SdsEventHandleRecord *handle, char *name);

SdsAction *add_lifetime_label(SdsSourceLocationRecord *location, int home_kind, int home_value,
                              SdsSourceVariableAnalysis *binding)
{
  SdsAction *action;
  SdsBasicBlock *owner;
  SdsEventHandleRecord *handle;

  alloc_action(&action);
  action->kind = SDS_ACTION_SOURCE_LABEL;
  action->source_location = location;
  handle = get_act_handle(location->event_position);
  owner = handle->owner;
  ins_action2(owner, handle, action, 0);

  if (home_kind == 0)
    add_home_dead_at(owner, handle, binding->name);
  else if (home_kind == SDS_HOME_REGISTER)
    add_home_reg_at(owner, handle, home_value, binding->name);
  else if (home_kind == SDS_HOME_FRAME && home_value < 0)
    add_home_frame_at(owner, handle, -home_value, binding->name);

  return action;
}
