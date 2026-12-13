#include "compiler_abi.h"
extern unsigned int membership_set_bits;
extern unsigned int __cdecl padded_size_c(unsigned int logical_count);
extern unsigned int membership_count;
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern SdsBitmapChunk *alias_class_owner_sets[32];
extern unsigned int __cdecl lv_block_masks(SdsSourceFlowBlock *block, SdsBitmapChunk *first_accumulated_mask, SdsBitmapChunk *second_accumulated_mask, SdsBitmapChunk *work_mask);
unsigned int __cdecl lv_local_sets(SdsSourceFlowBlock *first_block);

unsigned int __cdecl lv_local_sets(SdsSourceFlowBlock *first_block)
{
  unsigned int result;
  SdsSourceFlowBlock *block;
  int i;
  SdsBitmapChunk *work_mask;
  SdsBitmapChunk *second_accumulated_mask;
  SdsBitmapChunk *first_accumulated_mask;

  membership_set_bits = padded_size_c(membership_count);
  first_accumulated_mask = bv_new(membership_set_bits, 0);
  second_accumulated_mask = bv_new(membership_set_bits, 0);
  work_mask = bv_new(membership_set_bits, 0);
  for ( i = 0; i < 32; ++i )
    alias_class_owner_sets[i] = 0;
  result = (unsigned int)first_block;
  for ( block = first_block; block; block = block->next )
  {
    lv_block_masks(block, first_accumulated_mask, second_accumulated_mask, work_mask);
    result = (unsigned int)block->next;
  }
  return result;
}
