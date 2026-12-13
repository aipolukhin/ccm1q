#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int home_frames_off;
extern int statement_kinds_seen;
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *__cdecl add_data_int(unsigned int data_space, unsigned int value, unsigned int width);

SdsAction *__cdecl add_data_int(unsigned int data_space, unsigned int value, unsigned int width)
{
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_INTEGER;
  action->payload = data_space;
  action->integer_value = value;
  action->sequence_or_payload = width;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
