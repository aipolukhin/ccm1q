/* 00409b70 add_nop (READ: action kind 20) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *add_nop() __asm__("FUN_00409b70");

SdsCompilerActionCandidate *add_nop()
{
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  output->kind_15 = 20;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
