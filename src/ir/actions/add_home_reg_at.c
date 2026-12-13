#include "compiler_abi.h"
#include "ir_action_codes.h"

SdsAction **alloc_action(SdsAction **output);
size_t lib_strlen(const char *Str);
unsigned int allocate_action_bytes(unsigned int *, size_t);
char *lib_strcpy(char *Destination, const char *Source);
int ins_action2(SdsBasicBlock *owner, SdsEventHandleRecord *handle, SdsAction *action, unsigned short owner_flags);
SdsAction *add_home_reg_at(SdsBasicBlock *owner, SdsEventHandleRecord *handle, unsigned int home_register, char *Source);

SdsAction *add_home_reg_at(
        SdsBasicBlock *owner,
        SdsEventHandleRecord *handle,
        unsigned int home_register,
        char *Source)
{
  size_t name_length;
  SdsAction *new_action;
  SdsAction *output;

  alloc_action(&output);
  new_action = output;
  output->kind = SDS_ACTION_VARIABLE_HOME;
  new_action->home_kind = SDS_HOME_REGISTER;
  new_action->home_register = home_register;
  name_length = lib_strlen(Source);
  allocate_action_bytes(&new_action->sequence_or_payload, name_length + 1);
  lib_strcpy((char *)new_action->sequence_or_payload, Source);
  ins_action2(owner, handle, output, 0);
  return output;
}
