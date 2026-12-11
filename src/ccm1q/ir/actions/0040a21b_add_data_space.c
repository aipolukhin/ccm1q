/* 0040a21b add_data_space (READ: action kind 17) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl allocate_action_bytes(unsigned int *, size_t) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");

SdsCompilerActionCandidate *__cdecl add_data_space(
        unsigned int section,
        char export_symbol,
        unsigned int alignment,
        unsigned int size_bytes,
        char *name)
{
  size_t text_length; // eax
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  action = output;
  output->kind_15 = 17;
  action->polymorphic_payload_18 = section;
  LOBYTE(action->space_export_word_1c) = export_symbol;
  action->sequence_or_payload_20 = alignment;
  action->space_size_24 = size_bytes;
  text_length = lib_strlen(name);
  allocate_action_bytes(&action->space_name_address_28, text_length + 1);
  lib_strcpy((char *)action->space_name_address_28, name);
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
