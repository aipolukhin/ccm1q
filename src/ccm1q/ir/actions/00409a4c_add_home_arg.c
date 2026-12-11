/* 00409a4c BINARY: append a kind-10 argument home before the current block's tail. */
#include "ccm1q_raw.h"

extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **) __asm__("FUN_0042991e");
extern _DWORD *__cdecl allocate_action_bytes(_DWORD *result_slot, int byte_count) __asm__("FUN_00429a96");
extern int __cdecl insert_action_before_tail(_DWORD *block, int action, unsigned __int16 flags) __asm__("FUN_0040878c");
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern SdsCompilerBlockCandidate *current_block __asm__("DAT_004bd66c");

SdsCompilerActionCandidate *__cdecl add_home_arg(int argument_offset, const char *home_name) __asm__("FUN_00409a4c");

SdsCompilerActionCandidate *__cdecl add_home_arg(int argument_offset, const char *home_name)
{
  SdsCompilerActionCandidate *action;
  alloc_action(&action);
  action->kind_15 = 10;
  LOBYTE(action->polymorphic_payload_18) = 3;
  action->home_stack_offset_1c = argument_offset;
  allocate_action_bytes(&action->sequence_or_payload_20, (int)(lib_strlen(home_name) + 1));
  lib_strcpy((char *)action->sequence_or_payload_20, home_name);
  insert_action_before_tail((_DWORD *)current_block, (int)action, 0);
  return action;
}
