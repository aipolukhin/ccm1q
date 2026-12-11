/* 00409798 add_home_reg (READ: allocate_rule_register with a home name (a global register variable) when home_frames_wanted (option letter l) and asm output: an action kind 10 subtype 1 with the register and a copy of the name, at the head of current_block for a name in "(", else before its tail. Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int *__cdecl allocate_action_bytes(int *, __int16) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern int __cdecl insert_action_at_head(int, _DWORD *, unsigned __int16) __asm__("FUN_00408827");
extern int current_block __asm__("DAT_004bd66c");
extern int __cdecl insert_action_before_tail(_DWORD *, int, unsigned __int16) __asm__("FUN_0040878c");
SdsCompilerActionCandidate *__cdecl add_home_reg(unsigned int home_register, char *home_name) __asm__("FUN_00409798");

SdsCompilerActionCandidate *__cdecl add_home_reg(unsigned int home_register, char *home_name)
{
  __int16 name_length; // ax
  SdsCompilerActionCandidate *home_action; // [esp+Ch] [ebp-8h]
  SdsCompilerActionCandidate *new_action; // [esp+10h] [ebp-4h] BYREF

  alloc_action(&new_action);
  home_action = new_action;
  new_action->kind_15 = 10;
  LOBYTE(home_action->polymorphic_payload_18) = 1;
  home_action->home_register_1c = home_register;
  name_length = lib_strlen(home_name);
  allocate_action_bytes((int *)&home_action->sequence_or_payload_20, name_length + 1);
  lib_strcpy((char *)home_action->sequence_or_payload_20, home_name);
  if ( *home_name == 40 )
    insert_action_at_head(current_block, new_action, 0);
  else
    insert_action_before_tail((_DWORD *)current_block, (int)new_action, 0);
  return new_action;
}
