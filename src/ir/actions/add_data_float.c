#include "compiler_abi.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

extern int home_frames_off;
extern int statement_kinds_seen;
SdsAction **alloc_action(SdsAction **output);

SdsAction *add_data_float(unsigned int space_kind, unsigned int *value_words, unsigned int size_bytes)
{
  unsigned int second_word;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_FLOAT;
  action->payload = space_kind;
  second_word = value_words[1];
  action->first_float_word = *value_words;
  action->sequence_or_payload = second_word;
  action->float_size = size_bytes;
  insert_action_before_tail((SdsBasicBlock *)current_block, output, 0);
  return output;
}
