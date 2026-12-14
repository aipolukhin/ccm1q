#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "flow_blocks.h"
#include "ir_actions.h"
#include "ir_action_codes.h"

extern int home_frames_off;
extern int statement_kinds_seen;
SdsAction **alloc_action(SdsAction **output);

SdsAction *add_data_pad(unsigned int data_space, unsigned int padding_bytes)
{
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_PADDING;
  action->payload = data_space;
  action->padding_bytes = padding_bytes;
  insert_action_before_tail((SdsBasicBlock *)current_block, output, 0);
  return output;
}
