/* 00407d96 add_svstk_pop (READ: action kind 27) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before(int, int, _DWORD *, unsigned __int16) __asm__("FUN_00408c1f");
SdsCompilerActionCandidate *__cdecl add_svstk_pop(int block, int before_action) __asm__("FUN_00407d96");

SdsCompilerActionCandidate *__cdecl add_svstk_pop(int block, int before_action)
{
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  output->kind_15 = 27;
  insert_action_before(block, before_action, output, 8u);
  return output;
}
