#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "ir_data_actions.h"
#include "ir_action_codes.h"

extern int home_frames_off;
extern int statement_kinds_seen;
SdsAction **alloc_action(SdsAction **output);
size_t lib_strlen(const char *Str);
int *allocate_action_bytes(int *, short);
char *lib_strcpy(char *Destination, const char *Source);


SdsAction *add_data_address(unsigned int section, unsigned int size_bytes, unsigned int type_code, char *address_text)
{
  short text_length;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_ADDRESS;
  action->payload = section;
  action->address_size = size_bytes;
  action->sequence_or_payload = type_code;
  text_length = lib_strlen(address_text);
  allocate_action_bytes((int *)&action->data_text_address, text_length + 1);
  lib_strcpy((char *)action->data_text_address, address_text);
  insert_action_before_tail((SdsBasicBlock *)current_block, output, 0);
  return output;
}
