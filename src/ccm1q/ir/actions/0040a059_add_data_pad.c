/* 0040a059 add_data_pad (READ: action kind 14) */
#include "ccm1q_raw.h"
extern int home_frames_off __asm__("DAT_004be754");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl add_data_pad(unsigned int data_space, unsigned int padding_bytes) __asm__("FUN_0040a059");

SdsCompilerActionCandidate *__cdecl add_data_pad(unsigned int data_space, unsigned int padding_bytes)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  if ( home_frames_off )
    return nullptr;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind_15 = 14;
  action->polymorphic_payload_18 = data_space;
  action->padding_bytes_1c = padding_bytes;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
