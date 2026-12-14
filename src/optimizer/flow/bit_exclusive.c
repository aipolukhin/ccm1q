#include "compiler_abi.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
int free_bitmap(SdsBitmapChunk *bitmap);
int bv_and_any(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
int bit_exclusive(int owner_address, unsigned int bit_index, int target_address)
{
  SdsBitmapChunk *destination;

  const SdsSourceScopeOwner *owner = (const SdsSourceScopeOwner *)owner_address;
  const SdsSourceFlowBlock *target = (const SdsSourceFlowBlock *)target_address;
  if ( !owner->related_record_mask )
    return 0;
  destination = bv_new(definition_set_bits, 0);
  bv_cpy(destination, owner->related_record_mask);
  bv_set(destination, bit_index, 0);
  if ( bv_and_any(destination, target->reaching_definitions_in) )
  {
    free_bitmap(destination);
    return 0;
  }
  else
  {
    free_bitmap(destination);
    return 1;
  }
}
