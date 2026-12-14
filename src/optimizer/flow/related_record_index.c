#include "compiler_abi.h"
#include "object_uses.h"

SdsSourceRelatedRecord **allocate_related_record(SdsSourceRelatedRecord **output);
unsigned int definition_index(SdsSourceRelatedRecord *record);
unsigned int related_record_index(SdsSourceScopeOwner *owner)
{
  SdsSourceFlowBlock *block = current_use_context->owner_block;
  SdsSourceRelatedRecord *new_record;
  SdsSourceRelatedRecord *selected_record;
  SdsSourceRelatedRecord *output;

  for ( output = owner->related_records; output; output = output->next )
  {
    if ( output->is_free && output->definition_block == block && output->definition_statement == current_use_context )
      break;
  }
  if ( !output )
  {
    allocate_related_record(&output);
    new_record = output;
    new_record->record_index = definition_index(output);
    new_record->definition_block = block;
    new_record->definition_statement = current_use_context;
    new_record->owner = owner;
    new_record->next = owner->related_records;
    owner->related_records = output;
  }
  selected_record = output;
  output->is_free = 0;
  return selected_record->record_index;
}
