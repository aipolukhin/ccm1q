/* 00456ce5 lv_block_masks (READ: a block's variable masks +0x80/+0x7c from its statements forward (statement_owner_masks); called by lv_local_sets) */
#include "ccm1q_raw.h"
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern void __cdecl statement_owner_masks(SdsSourceStatementCandidate *statement, SdsBitmapChunkCandidate *first_accumulated_mask, SdsBitmapChunkCandidate *second_accumulated_mask) __asm__("FUN_00457000");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
unsigned int __cdecl lv_block_masks(SdsSourceFlowBlockCandidate *block, SdsBitmapChunkCandidate *first_accumulated_mask, SdsBitmapChunkCandidate *second_accumulated_mask, SdsBitmapChunkCandidate *work_mask) __asm__("FUN_00456ce5");

unsigned int __cdecl lv_block_masks(
        SdsSourceFlowBlockCandidate *block,
        SdsBitmapChunkCandidate *first_accumulated_mask,
        SdsBitmapChunkCandidate *second_accumulated_mask,
        SdsBitmapChunkCandidate *work_mask)
{
  unsigned int result; // eax
  SdsSourceStatementCandidate *statement; // [esp+14h] [ebp-8h]
  SdsSourceUseRecordCandidate *use_head_1c; // [esp+18h] [ebp-4h]

  if ( block->secondary_mask_80 )
  {
    bv_clear(block->secondary_mask_80);
    bv_clear(block->secondary_mask_7c);
  }
  else
  {
    block->secondary_mask_80 = bv_new(membership_set_bits, 0);
    block->secondary_mask_7c = bv_new(membership_set_bits, 0);
  }
  bv_clear(first_accumulated_mask);
  bv_clear(second_accumulated_mask);
  if ( block->branch_marker_24 == 7 )
  {
    use_head_1c = block->last_statement_or_phase_pointer_1c->use_head_1c;
    block->last_statement_or_phase_pointer_1c->use_head_1c = nullptr;
  }
  for ( statement = block->statement_head_18; statement; statement = statement->next_04 )
  {
    statement_owner_masks(statement, first_accumulated_mask, second_accumulated_mask);
    bv_cpy(work_mask, statement->secondary_mask_3c);
    bv_sub(work_mask, first_accumulated_mask);
    bv_or(block->secondary_mask_80, work_mask);
    bv_cpy(work_mask, statement->secondary_mask_38);
    bv_sub(work_mask, second_accumulated_mask);
    bv_or(block->secondary_mask_7c, work_mask);
  }
  result = (unsigned int)block;
  if ( block->branch_marker_24 == 7 )
  {
    block->last_statement_or_phase_pointer_1c->use_head_1c = use_head_1c;
    return (unsigned int)use_head_1c;
  }
  return result;
}
