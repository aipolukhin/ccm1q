/* 00461afe related_record_index (READ: the owner's related record for the current handle, its index) */
#include "ccm1q_raw.h"
extern void *current_use_context __asm__("DAT_004b8790");
extern SdsSourceRelatedRecordCandidate **__cdecl allocate_related_record(SdsSourceRelatedRecordCandidate **output) __asm__("FUN_00429d78");
extern unsigned int __cdecl definition_index(SdsSourceRelatedRecordCandidate *record) __asm__("FUN_004497c1");
unsigned int __cdecl related_record_index(SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00461afe");

unsigned int __cdecl related_record_index(SdsSourceScopeOwnerCandidate *owner)
{
  unsigned int context_identity; // [esp+10h] [ebp-Ch]
  SdsSourceRelatedRecordCandidate *new_record; // [esp+14h] [ebp-8h]
  SdsSourceRelatedRecordCandidate *selected_record; // [esp+14h] [ebp-8h]
  SdsSourceRelatedRecordCandidate *output; // [esp+18h] [ebp-4h] BYREF

  context_identity = *((_DWORD *)current_use_context + 3);
  for ( output = owner->related_records_50; output; output = output->next )
  {
    if ( output->status_14 && output->saved_context_value_0c == context_identity && output->current_context_10 == current_use_context )
      break;
  }
  if ( !output )
  {
    allocate_related_record(&output);
    new_record = output;
    new_record->record_index_04 = definition_index(output);
    new_record->saved_context_value_0c = context_identity;
    new_record->current_context_10 = current_use_context;
    new_record->owner_08 = owner;
    new_record->next = owner->related_records_50;
    owner->related_records_50 = output;
  }
  selected_record = output;
  output->status_14 = 0;
  return selected_record->record_index_04;
}
