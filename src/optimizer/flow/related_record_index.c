#include "compiler_abi.h"

extern void *current_use_context;
SdsSourceRelatedRecord **allocate_related_record(SdsSourceRelatedRecord **output);
unsigned int definition_index(SdsSourceRelatedRecord *record);
unsigned int related_record_index(SdsSourceScopeOwner *owner)
{
  unsigned int context_identity;
  SdsSourceRelatedRecord *new_record;
  SdsSourceRelatedRecord *selected_record;
  SdsSourceRelatedRecord *output;

  context_identity = (unsigned int)((const SdsSourceStatement *)current_use_context)->owner_block;
  for ( output = owner->related_records; output; output = output->next )
  {
    if ( output->is_free && output->saved_context_value == context_identity && output->current_context == current_use_context )
      break;
  }
  if ( !output )
  {
    allocate_related_record(&output);
    new_record = output;
    new_record->record_index = definition_index(output);
    new_record->saved_context_value = context_identity;
    new_record->current_context = current_use_context;
    new_record->owner = owner;
    new_record->next = owner->related_records;
    owner->related_records = output;
  }
  selected_record = output;
  output->is_free = 0;
  return selected_record->record_index;
}
