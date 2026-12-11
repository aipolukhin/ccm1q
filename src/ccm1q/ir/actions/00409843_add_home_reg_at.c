/* 00409843 add_home_reg_at (READ: action kind 10 subtype 1 at an event (ins_action2)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl allocate_action_bytes(unsigned int *, size_t) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl ins_action2(SdsCompilerBlockCandidate *owner, SdsEventHandleRecordCandidate *handle, SdsCompilerActionCandidate *action, unsigned __int16 owner_flags) __asm__("FUN_0040887c");
SdsCompilerActionCandidate *__cdecl add_home_reg_at(SdsCompilerBlockCandidate *owner, SdsEventHandleRecordCandidate *handle, unsigned int home_register, char *Source) __asm__("FUN_00409843");

SdsCompilerActionCandidate *__cdecl add_home_reg_at(
        SdsCompilerBlockCandidate *owner,
        SdsEventHandleRecordCandidate *handle,
        unsigned int home_register,
        char *Source)
{
  size_t name_length; // eax
  SdsCompilerActionCandidate *new_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *output; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&output);
  new_action = output;
  output->kind_15 = 10;
  LOBYTE(new_action->polymorphic_payload_18) = 1;
  new_action->home_register_1c = home_register;
  name_length = lib_strlen(Source);
  allocate_action_bytes(&new_action->sequence_or_payload_20, name_length + 1);
  lib_strcpy((char *)new_action->sequence_or_payload_20, Source);
  ins_action2(owner, handle, output, 0);
  return output;
}
