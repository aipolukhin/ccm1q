#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int home_frames_off;
extern int statement_kinds_seen;
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *__cdecl add_data_float(unsigned int space_kind, unsigned int *value_words, unsigned int size_bytes);

SdsAction *__cdecl add_data_float(unsigned int space_kind, unsigned int *value_words, unsigned int size_bytes)
{
  unsigned int second_word;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_FLOAT;
  action->payload = space_kind;
  second_word = value_words[1];
  action->first_float_word = *value_words;
  action->sequence_or_payload = second_word;
  action->float_size = size_bytes;
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
