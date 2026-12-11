/* 0040855c add_label_action_at_head (READ: action kind 5 at the block head (bb_aire)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD __cdecl insert_action_at_head(int, SdsCompilerActionCandidate *, _DWORD) __asm__("FUN_00408827");
SdsCompilerActionCandidate *__cdecl add_label_action_at_head(int block, unsigned int label_symbol) __asm__("FUN_0040855c");

SdsCompilerActionCandidate *__cdecl add_label_action_at_head(int block, unsigned int label_symbol)
{
  SdsCompilerActionCandidate *label_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  label_action = output;
  output->kind_15 = 5;
  label_action->polymorphic_payload_18 = label_symbol;
  insert_action_at_head(block, output, 0);
  return output;
}
