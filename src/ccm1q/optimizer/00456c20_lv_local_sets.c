/* 00456c20 lv_local_sets (READ: phase "Live Variable Analysis and Dead Code": allocates the bit vectors (bv_new) and fills each block's sets (00456ce5)) */
#include "ccm1q_raw.h"
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern unsigned int __cdecl padded_size_c(unsigned int logical_count) __asm__("FUN_00449b67");
extern unsigned int membership_count __asm__("DAT_004bd64c");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern SdsBitmapChunkCandidate *ccm1q_ref_004b86c8[32] __asm__("DAT_004b86c8");
extern unsigned int __cdecl lv_block_masks(SdsSourceFlowBlockCandidate *block, SdsBitmapChunkCandidate *first_accumulated_mask, SdsBitmapChunkCandidate *second_accumulated_mask, SdsBitmapChunkCandidate *work_mask) __asm__("FUN_00456ce5");
unsigned int __cdecl lv_local_sets(SdsSourceFlowBlockCandidate *first_block) __asm__("FUN_00456c20");

unsigned int __cdecl lv_local_sets(SdsSourceFlowBlockCandidate *first_block)
{
  unsigned int result; // eax
  SdsSourceFlowBlockCandidate *block; // [esp+Ch] [ebp-14h]
  int i; // [esp+10h] [ebp-10h]
  SdsBitmapChunkCandidate *work_mask; // [esp+14h] [ebp-Ch]
  SdsBitmapChunkCandidate *second_accumulated_mask; // [esp+18h] [ebp-8h]
  SdsBitmapChunkCandidate *first_accumulated_mask; // [esp+1Ch] [ebp-4h]

  membership_set_bits = padded_size_c(membership_count);
  first_accumulated_mask = bv_new(membership_set_bits, 0);
  second_accumulated_mask = bv_new(membership_set_bits, 0);
  work_mask = bv_new(membership_set_bits, 0);
  for ( i = 0; i < 32; ++i )
    ccm1q_ref_004b86c8[i] = nullptr;
  result = (unsigned int)first_block;
  for ( block = first_block; block; block = block->next )
  {
    lv_block_masks(block, first_accumulated_mask, second_accumulated_mask, work_mask);
    result = (unsigned int)block->next;
  }
  return result;
}
