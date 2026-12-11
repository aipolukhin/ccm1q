/* 00409fd3 add_data_float (READ: action kind 13 (floating initializers): none when the home frames are off; else flag 0x200 of statement_kinds_seen set, a new action (alloc_action) of kind 13 with the space kind (+0x18), the constant's two words (+0x1c, +0x20) and the size (+0x24), put before the current block's tail (insert_action_before_tail). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int home_frames_off __asm__("DAT_004be754");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl add_data_float(unsigned int space_kind, unsigned int *value_words, unsigned int size_bytes) __asm__("FUN_00409fd3");

SdsCompilerActionCandidate *__cdecl add_data_float(unsigned int space_kind, unsigned int *value_words, unsigned int size_bytes)
{
  unsigned int second_word; // eax
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  if ( home_frames_off )
    return nullptr;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind_15 = 13;
  action->polymorphic_payload_18 = space_kind;
  second_word = value_words[1];
  action->first_float_word_1c = *value_words;
  action->sequence_or_payload_20 = second_word;
  action->float_size_24 = size_bytes;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
