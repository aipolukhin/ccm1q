/* 0040a0cc add_data_address (READ: action kind 15) */
#include "ccm1q_raw.h"
#include "ir_data_actions.h"
extern int home_frames_off __asm__("DAT_004be754");
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int *__cdecl allocate_action_bytes(int *, __int16) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
extern int current_block __asm__("DAT_004bd66c");

SdsCompilerActionCandidate *__cdecl add_data_address(unsigned int section, unsigned int size_bytes, unsigned int type_code, char *address_text)
{
  __int16 text_length; // ax
  SdsCompilerActionCandidate *action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  if ( home_frames_off )
    return nullptr;
  statement_kinds_seen |= 0x200u;
  alloc_action(&output);
  action = output;
  output->kind_15 = 15;
  action->polymorphic_payload_18 = section;
  action->address_size_1c = size_bytes;
  action->sequence_or_payload_20 = type_code;
  text_length = lib_strlen(address_text);
  allocate_action_bytes((int *)&action->data_text_address_24, text_length + 1);
  lib_strcpy((char *)action->data_text_address_24, address_text);
  insert_action_before_tail((_DWORD *)current_block, (int)output, 0);
  return output;
}
