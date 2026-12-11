/* 00409b1b add_param_decl (READ: action kind 19 (parameter slot)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");
SdsCompilerActionCandidate *__cdecl add_param_decl(unsigned int parameter_symbol, int parameter_slot) __asm__("FUN_00409b1b");

SdsCompilerActionCandidate *__cdecl add_param_decl(unsigned int parameter_symbol, int parameter_slot)
{
  SdsCompilerActionCandidate *parameter_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  parameter_action = output;
  output->kind_15 = 19;
  parameter_action->polymorphic_payload_18 = parameter_symbol;
  *(_DWORD *)(parameter_symbol + 40) = parameter_slot;
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
