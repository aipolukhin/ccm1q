/* 004078ef init_block_tail (READ: action kind 23, the tail sentinel of a block) */
#include "ccm1q_raw.h"
extern int __cdecl save_action_context(int, _DWORD *) __asm__("FUN_0040a9e7");
extern int __cdecl restore_action_context(int, _DWORD *) __asm__("FUN_0040aa11");
extern char opt_56 __asm__("DAT_004be696");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD *__cdecl new_item(int, int) __asm__("FUN_0040af4d");
SdsCompilerActionCandidate *__cdecl init_block_tail(int block) __asm__("FUN_004078ef");

SdsCompilerActionCandidate *__cdecl init_block_tail(int block)
{
  _DWORD *tail_item; // eax
  SdsCompilerActionCandidate *result; // eax
  _DWORD saved_context[3]; // [esp+Ch] [ebp-18h] BYREF
  SdsCompilerActionCandidate *tail_action; // [esp+18h] [ebp-Ch]
  int block_with_tail; // [esp+1Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+20h] [ebp-4h] BYREF

  if ( opt_56 )
  {
    save_action_context(block, saved_context);
    restore_action_context(block, saved_context);
  }
  alloc_action(&output);
  tail_action = output;
  output->next = nullptr;
  tail_action->previous = nullptr;
  tail_action->kind_15 = 23;
  tail_item = new_item(block, (int)output);
  tail_action->polymorphic_0c = (unsigned int)tail_item;
  block_with_tail = block;
  *(_DWORD *)(block + 16) = output;
  result = output;
  *(_DWORD *)(block_with_tail + 20) = output;
  return result;
}
