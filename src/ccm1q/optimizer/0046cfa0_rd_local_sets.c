/* 0046cfa0 rd_local_sets (READ: phase "Reaching Definitions Analysis": bit vectors and per block 0046d0d4) */
#include "ccm1q_raw.h"
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int __cdecl padded_size_a(unsigned int logical_count) __asm__("FUN_00449ac5");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern unsigned int __cdecl rd_block_masks(SdsSourceFlowBlockCandidate *block, SdsBitmapChunkCandidate *accumulated_mask, SdsBitmapChunkCandidate *work_mask) __asm__("FUN_0046d0d4");
unsigned int __cdecl rd_local_sets(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_0046cfa0");

unsigned int __cdecl rd_local_sets(SdsSourceFlowBlockCandidate *first_block)
{
  unsigned int result; // eax
  struct SdsSourceRelatedRecordCandidate *related_record; // [esp+Ch] [ebp-1Ch]
  SdsBitmapChunkCandidate *related_mask; // [esp+10h] [ebp-18h]
  SdsSourceScopeOwnerCandidate *mask_owner; // [esp+14h] [ebp-14h]
  SdsSourceScopeOwnerCandidate *owner; // [esp+18h] [ebp-10h]
  SdsSourceFlowBlockCandidate *block; // [esp+1Ch] [ebp-Ch]
  SdsBitmapChunkCandidate *accumulated_mask; // [esp+20h] [ebp-8h]
  SdsBitmapChunkCandidate *work_mask; // [esp+24h] [ebp-4h]

  definition_set_bits = padded_size_a(definition_count);
  for ( owner = scope_owner_list; owner; owner = owner->next_in_source_owner_list_00 )
  {
    mask_owner = owner;
    if ( owner->related_records_50 && !owner->related_record_mask_54 )
    {
      mask_owner = owner;
      owner->related_record_mask_54 = bv_new(definition_set_bits, 0);
    }
    related_mask = mask_owner->related_record_mask_54;
    for ( related_record = mask_owner->related_records_50; related_record; related_record = related_record->next )
    {
      if ( !related_record->status_14 )
        bv_set(related_mask, related_record->record_index_04, 1);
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
