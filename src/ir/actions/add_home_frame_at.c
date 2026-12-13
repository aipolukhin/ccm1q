#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **alloc_action(SdsAction **output);
extern size_t lib_strlen(const char *Str);
extern unsigned int allocate_action_bytes(unsigned int *, size_t);
extern char *lib_strcpy(char *Destination, const char *Source);
extern int ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
SdsAction *add_home_frame_at(SdsBasicBlock *owner, SdsEventHandleRecord *handle, unsigned int frame_offset, char *Source);

SdsAction *add_home_frame_at(
        SdsBasicBlock *owner,
        SdsEventHandleRecord *handle,
        unsigned int frame_offset,
        char *Source)
{
  size_t name_length;
  SdsAction *new_action;
  SdsAction *output;

  alloc_action(&output);
  new_action = output;
  output->kind = SDS_ACTION_VARIABLE_HOME;
  CCM1Q_LOW_U8(new_action->payload) = 2;
  new_action->home_stack_offset = frame_offset;
  name_length = lib_strlen(Source);
  allocate_action_bytes(&new_action->sequence_or_payload, name_length + 1);
  lib_strcpy((char *)new_action->sequence_or_payload, Source);
  ins_action2(owner, handle, output, 0);
  return output;
}
