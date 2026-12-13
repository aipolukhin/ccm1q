#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "ir_action_codes.h"
extern int home_frames_off;
extern int statement_kinds_seen;
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern size_t __cdecl lib_strlen(const char *Str);
extern int *__cdecl allocate_action_bytes(int *, short);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;

SdsAction *__cdecl add_data_address(unsigned int section, unsigned int size_bytes, unsigned int type_code, char *address_text)
{
  short text_length;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_ADDRESS;
  action->payload = section;
  action->address_size = size_bytes;
  action->sequence_or_payload = type_code;
  text_length = lib_strlen(address_text);
  allocate_action_bytes((int *)&action->data_text_address, text_length + 1);
  lib_strcpy((char *)action->data_text_address, address_text);
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
