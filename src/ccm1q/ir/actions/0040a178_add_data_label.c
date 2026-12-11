/* 0040a178 add_data_label (READ: action kind 16) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern int home_frames_off __asm__("DAT_004be754");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int *__cdecl allocate_action_bytes(int *, __int16) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");

SdsCompilerActionCandidate *__cdecl add_data_label(int section, int alignment, char *label)
{
  __int16 text_length; // ax
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  if ( home_frames_off )
    return nullptr;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind_15 = 16;
  action->polymorphic_payload_18 = section;
  action->label_alignment_1c = alignment;
  text_length = lib_strlen(label);
  allocate_action_bytes((int *)&action->sequence_or_payload_20, text_length + 1);
  lib_strcpy((char *)action->sequence_or_payload_20, label);
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
