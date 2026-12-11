/* 004082c2 bb_acexp (BINARY_TAG: string bb_acexp) */
#include "ccm1q_raw.h"
extern SdsEventHandleRecordCandidate *__cdecl get_act_handle(unsigned int event_index) __asm__("FUN_00449627");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_acexp[] __asm__("s_bb_acexp_004a1870");
extern SdsCompilerActionCandidate **__cdecl alloc_action(SdsCompilerActionCandidate **output) __asm__("FUN_0042991e");
extern int __cdecl ins_action2(SdsCompilerBlockCandidate *owner, SdsEventHandleRecordCandidate *handle, SdsCompilerActionCandidate *action, unsigned __int16 owner_flags) __asm__("FUN_0040887c");
SdsCompilerActionCandidate *__cdecl bb_acexp(unsigned int event_index, SdsNodeCandidate *expression, unsigned int sequence) __asm__("FUN_004082c2");

SdsCompilerActionCandidate *__cdecl bb_acexp(
        unsigned int event_index,
        SdsNodeCandidate *expression,
        unsigned int sequence)
{
  SdsCompilerActionCandidate *new_action; // [esp+Ch] [ebp-10h]
  SdsEventHandleRecordCandidate *handle; // [esp+10h] [ebp-Ch]
  SdsCompilerActionCandidate *output; // [esp+14h] [ebp-8h] BYREF
  SdsCompilerBlockCandidate *owner; // [esp+18h] [ebp-4h]

  if ( !expression )
    return nullptr;
  handle = get_act_handle(event_index);
  if ( !handle )
    ccm_template_error(str_bb_acexp);
  owner = handle->owner_0c;
  alloc_action(&output);
  new_action = output;
  output->kind_15 = 2;
  new_action->polymorphic_payload_18 = (unsigned int)expression;
  new_action->sequence_or_payload_20 = sequence;
  ins_action2(owner, handle, output, 0x18u);
  return output;
}
