/* 00409acf add_local_decl (READ: action kind 18 (block auto variable)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl add_local_decl(unsigned int local_symbol) __asm__("FUN_00409acf");

SdsCompilerActionCandidate *__cdecl add_local_decl(unsigned int local_symbol)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  action = output;
  output->kind_15 = 18;
  action->polymorphic_payload_18 = local_symbol;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
