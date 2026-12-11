/* 004083a1 add_asm_action (READ: sets has_inline_asm, action kind 4, inserted with code 56) */
#include "ccm1q_raw.h"
extern char has_inline_asm __asm__("DAT_004be87c");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern _DWORD *__cdecl new_item(int, int) __asm__("FUN_0040af4d");
extern _DWORD __cdecl insert_action_before_tail(int, SdsCompilerActionCandidate *, int) __asm__("FUN_0040878c");
SdsCompilerActionCandidate *__cdecl add_asm_action(int block, unsigned int first_text_record, unsigned int last_text_record) __asm__("FUN_004083a1");

SdsCompilerActionCandidate *__cdecl add_asm_action(int block, unsigned int first_text_record, unsigned int last_text_record)
{
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  has_inline_asm = 1;
  alloc_action(&output);
  action = output;
  output->kind_15 = 4;
  action->polymorphic_payload_18 = first_text_record;
  action->last_asm_text_record_1c = last_text_record;
  action->polymorphic_0c = (unsigned int)new_item(block, (int)output);
  insert_action_before_tail(block, output, 56);
  return output;
}
