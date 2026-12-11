/* 00409bb3 add_scope_begin (READ: action kind 24 ({)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *add_scope_begin() __asm__("FUN_00409bb3");

SdsCompilerActionCandidate *add_scope_begin()
{
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  output->kind_15 = 24;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
