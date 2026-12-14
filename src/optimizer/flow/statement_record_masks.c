#include "compiler_abi.h"

void bv_clear(SdsBitmapChunk *destination);
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int statement_record_masks(SdsSourceStatement *statement, SdsBitmapChunk *accumulated_mask, SdsBitmapChunk *block_mask);

unsigned int statement_record_masks(
        SdsSourceStatement *statement,
        SdsBitmapChunk *accumulated_mask,
        SdsBitmapChunk *block_mask)
{
  unsigned int result;
  int cleared_index;
  int cleared_record_count;
  int generated_index;
  int generated_record_count;
  SdsBitmapChunk *source;
  const SdsSourceOwnerIndexChunk *generated_chunk;
  const SdsSourceOwnerIndexChunk *cleared_chunk;
  const SdsSourceUseRecord *use_record;

  if ( statement->generated_definitions )
  {
    bv_clear(statement->generated_definitions);
    bv_clear(statement->killed_definitions);
  }
  else
  {
    statement->generated_definitions = bv_new(definition_set_bits, 0);
    statement->killed_definitions = bv_new(definition_set_bits, 0);
  }
  result = (unsigned int)statement->first_use;
  for ( use_record = statement->first_use; use_record; use_record = use_record->next )
  {
    if ( !use_record->alias_class && use_record->record_indices )
    {
      for ( generated_chunk = use_record->record_indices; generated_chunk; generated_chunk = generated_chunk->next )
      {
        generated_record_count = generated_chunk->count;
        for ( generated_index = 0; generated_index < generated_record_count; ++generated_index )
          bv_set(statement->generated_definitions, generated_chunk->indices[generated_index], 1);
      }
      const SdsSourceScopeOwner *owner = use_record->owner_identity;
      source = owner->related_record_mask;
      bv_or(block_mask, source);
      bv_or(statement->killed_definitions, source);
      for ( cleared_chunk = use_record->record_indices; cleared_chunk; cleared_chunk = cleared_chunk->next )
      {
        cleared_record_count = cleared_chunk->count;
        for ( cleared_index = 0; cleared_index < cleared_record_count; ++cleared_index )
          bv_set(statement->killed_definitions, cleared_chunk->indices[cleared_index], 0);
      }
      bv_or(accumulated_mask, statement->killed_definitions);
    }
    result = (unsigned int)use_record->next;
  }
  return result;
}
