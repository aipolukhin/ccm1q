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

SdsAction *__cdecl add_data_label(int section, int alignment, char *label)
{
  short text_length;
  SdsAction *action;
  SdsAction *output;

  if ( home_frames_off )
    return 0;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_LABEL;
  action->payload = section;
  action->label_alignment = alignment;
  text_length = lib_strlen(label);
  allocate_action_bytes((int *)&action->sequence_or_payload, text_length + 1);
  lib_strcpy((char *)action->sequence_or_payload, label);
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
