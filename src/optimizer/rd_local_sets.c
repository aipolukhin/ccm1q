#include "compiler_abi.h"
extern unsigned int definition_set_bits;
extern unsigned int __cdecl padded_size_a(unsigned int logical_count);
extern unsigned int definition_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern unsigned int __cdecl rd_block_masks(SdsSourceFlowBlock *block, SdsBitmapChunk *accumulated_mask, SdsBitmapChunk *work_mask);
unsigned int __cdecl rd_local_sets(SdsSourceFlowBlock *first_block);

unsigned int __cdecl rd_local_sets(SdsSourceFlowBlock *first_block)
{
  unsigned int result;
  struct SdsSourceRelatedRecord *related_record;
  SdsBitmapChunk *related_mask;
  SdsSourceScopeOwner *mask_owner;
  SdsSourceScopeOwner *owner;
  SdsSourceFlowBlock *block;
  SdsBitmapChunk *accumulated_mask;
  SdsBitmapChunk *work_mask;

  definition_set_bits = padded_size_a(definition_count);
  for ( owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list )
  {
    mask_owner = owner;
    if ( owner->related_records && !owner->related_record_mask )
    {
      mask_owner = owner;
      owner->related_record_mask = bv_new(definition_set_bits, 0);
    }
    related_mask = mask_owner->related_record_mask;
    for ( related_record = mask_owner->related_records; related_record; related_record = related_record->next )
    {
      if ( !related_record->is_free )
        bv_set(related_mask, related_record->record_index, 1);
    }
  }
  accumulated_mask = bv_new(definition_set_bits, 0);
  work_mask = bv_new(definition_set_bits, 0);
  result = (unsigned int)first_block;
  for ( block = first_block; block; block = block->next )
  {
    rd_block_masks(block, accumulated_mask, work_mask);
    result = (unsigned int)block->next;
  }
  return result;
}
