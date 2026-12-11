/* 00409efc new_data_string_action (READ: action kind 11) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD __cdecl allocate_action_bytes(unsigned int *, int) __asm__("FUN_00429a96");
SdsCompilerActionCandidate *__cdecl new_data_string_action(unsigned int data_space, unsigned int alignment, unsigned int label_number) __asm__("FUN_00409efc");

SdsCompilerActionCandidate *__cdecl new_data_string_action(unsigned int data_space, unsigned int alignment, unsigned int label_number)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  action = output;
  output->kind_15 = 11;
  action->string_alignment_1c = alignment;
  action->sequence_or_payload_20 = label_number;
  action->polymorphic_payload_18 = data_space;
  allocate_action_bytes(&action->data_text_address_24, 47);
  return output;
}
