#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern SdsEventHandleRecord *__cdecl get_act_handle(unsigned int event_index);
extern int __cdecl ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
extern int __cdecl add_home_reg_at(int, int, int, char *Source);
extern int __cdecl add_home_frame_at(int, int, int, char *Source);
extern int __cdecl add_home_dead_at(int, int, char *Source);
SdsAction *__cdecl add_lifetime_label(unsigned int payload, unsigned int event_index, int home_kind, int home_value, int symbol);

SdsAction *__cdecl add_lifetime_label(unsigned int payload, unsigned int event_index, int home_kind, int home_value, int symbol)
{
  SdsAction *label_action;
  char *Source;
  SdsAction *output;
  SdsBasicBlock *owner;
  SdsEventHandleRecord *handle;

  alloc_action(&output);
  label_action = output;
  output->kind = SDS_ACTION_SOURCE_LABEL;
  label_action->payload = payload;
  handle = get_act_handle(event_index);
  owner = handle->owner;
  ins_action2(owner, handle, output, 0);
  Source = (char *)(symbol + 48);
  if ( home_kind )
  {
    if ( home_kind == 1 )
    {
      add_home_reg_at((int)owner, (int)handle, home_value, Source);
    }
    else if ( home_kind == 2 && home_value < 0 )
    {
      add_home_frame_at((int)owner, (int)handle, -home_value, Source);
    }
  }
  else
  {
    add_home_dead_at((int)owner, (int)handle, Source);
  }
  return output;
}
