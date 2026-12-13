#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern unsigned int __cdecl allocate_action_bytes(unsigned int *, int);
SdsAction *__cdecl new_data_string_action(unsigned int data_space, unsigned int alignment, unsigned int label_number);

SdsAction *__cdecl new_data_string_action(unsigned int data_space, unsigned int alignment, unsigned int label_number)
{
  SdsAction *action;
  SdsAction *output;

  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_STRING;
  action->string_alignment = alignment;
  action->sequence_or_payload = label_number;
  action->payload = data_space;
  allocate_action_bytes(&action->data_text_address, 47);
  return output;
}
