/* 00408411 add_label_action (READ: action kind 5 (label symbol)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *block, unsigned int label_symbol) __asm__("FUN_00408411");

SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *block, unsigned int label_symbol)
{
  SdsCompilerActionCandidate *label_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  label_action = output;
  output->kind_15 = 5;
  label_action->polymorphic_payload_18 = label_symbol;
  insert_action_before_tail(block, (int)output, 0);
  return output;
}
