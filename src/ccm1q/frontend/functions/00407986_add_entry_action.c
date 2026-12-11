/* 00407986 add_entry_action (READ: action kind 30 after bb_beg in dofunc) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD *__cdecl new_item(int, int) __asm__("FUN_0040af4d");
extern _DWORD __cdecl insert_action_before_tail(int, SdsCompilerActionCandidate *, _DWORD) __asm__("FUN_0040878c");
int __cdecl add_entry_action(int entry_block) __asm__("FUN_00407986");

int __cdecl add_entry_action(int entry_block)
{
  SdsCompilerActionCandidate *entry_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  entry_action = output;
  output->kind_15 = 30;
  entry_action->polymorphic_0c = (unsigned int)new_item(entry_block, (int)output);
  return insert_action_before_tail(entry_block, output, 0);
}
