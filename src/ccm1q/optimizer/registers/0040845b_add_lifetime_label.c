/* 0040845b add_lifetime_label (READ: action kind 5 for a lifetime event (after add_sclife)) */
#include "ccm1q_raw.h"
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern int __cdecl ins_action2(SdsCompilerBlockCandidate *owner, SdsEventHandleRecordCandidate *handle, SdsCompilerActionCandidate *action, unsigned __int16 owner_flags) __asm__("FUN_0040887c");
extern int __cdecl add_home_reg_at(int, int, int, char *Source) __asm__("FUN_00409843");
extern int __cdecl add_home_frame_at(int, int, int, char *Source) __asm__("FUN_0040994b");
extern int __cdecl add_home_dead_at(int, int, char *Source) __asm__("FUN_004099d0");
SdsCompilerActionCandidate *__cdecl add_lifetime_label(unsigned int payload, unsigned int event_index, int home_kind, int home_value, int symbol) __asm__("FUN_0040845b");

SdsCompilerActionCandidate *__cdecl add_lifetime_label(unsigned int payload, unsigned int event_index, int home_kind, int home_value, int symbol)
{
  SdsCompilerActionCandidate *label_action; // [esp+10h] [ebp-14h]
  char *Source; // [esp+14h] [ebp-10h]
  SdsCompilerActionCandidate *output; // [esp+18h] [ebp-Ch] BYREF
  SdsCompilerBlockCandidate *owner; // [esp+1Ch] [ebp-8h]
  SdsEventHandleRecordCandidate *handle; // [esp+20h] [ebp-4h]

  alloc_action(&output);
  label_action = output;
  output->kind_15 = 5;
  label_action->polymorphic_payload_18 = payload;
  handle = get_act_handle(event_index);
  owner = handle->owner_0c;
  ins_action2(owner, handle, output, 0);
  Source = (char *)(symbol + 48);
  if ( home_kind )
  {
    if ( home_kind == 1 )
    {
      add_home_reg_at((int)owner, (int)handle, home_value, Source);
    }
    else if ( home_kind == 2 && home_value < 0 )
    {
      add_home_frame_at((int)owner, (int)handle, -home_value, Source);
    }
  }
  else
  {
    add_home_dead_at((int)owner, (int)handle, Source);
  }
  return output;
}
