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


SdsAction *add_data_label(int section, int alignment, char *label)
{
  short text_length;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_LABEL;
  action->payload = section;
  action->label_alignment = alignment;
  text_length = lib_strlen(label);
  allocate_action_bytes((int *)&action->sequence_or_payload, text_length + 1);
  lib_strcpy((char *)action->sequence_or_payload, label);
  insert_action_before_tail((SdsBasicBlock *)current_block, output, 0);
  return output;
}
