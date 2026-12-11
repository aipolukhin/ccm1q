/* 0046d0d4 rd_block_masks (READ: a block's record masks +0x6c/+0x70 from its statements backward (statement_record_masks); called by rd_local_sets) */
#include "ccm1q_raw.h"
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int __cdecl statement_record_masks(SdsSourceStatementCandidate *statement, SdsBitmapChunkCandidate *accumulated_mask, SdsBitmapChunkCandidate *block_mask) __asm__("FUN_0046d226");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
unsigned int __cdecl rd_block_masks(SdsSourceFlowBlockCandidate *block, SdsBitmapChunkCandidate *accumulated_mask, SdsBitmapChunkCandidate *work_mask) __asm__("FUN_0046d0d4");

unsigned int __cdecl rd_block_masks(
        SdsSourceFlowBlockCandidate *block,
        SdsBitmapChunkCandidate *accumulated_mask,
        SdsBitmapChunkCandidate *work_mask)
{
  unsigned int result; // eax
  SdsSourceStatementCandidate *statement; // [esp+14h] [ebp-8h]
  SdsSourceUseRecordCandidate *use_head_1c; // [esp+18h] [ebp-4h]

  if ( block->record_mask_6c )
  {
    bv_clear(block->record_mask_6c);
    bv_clear(block->record_mask_70);
  }
  else
  {
    block->record_mask_6c = bv_new(definition_set_bits, 0);
    block->record_mask_70 = bv_new(definition_set_bits, 0);
  }
  bv_clear(accumulated_mask);
  if ( block->branch_marker_24 == 7 )
  {
    use_head_1c = block->last_statement_or_phase_pointer_1c->use_head_1c;
    block->last_statement_or_phase_pointer_1c->use_head_1c = nullptr;
  }
  for ( statement = block->last_statement_or_phase_pointer_1c; statement; statement = statement->previous_08 )
  {
    statement_record_masks(statement, accumulated_mask, block->record_mask_70);
    bv_cpy(work_mask, statement->local_record_mask_28);
    bv_sub(work_mask, accumulated_mask);
    bv_or(block->record_mask_6c, work_mask);
  }
  bv_sub(block->record_mask_70, block->record_mask_6c);
  result = (unsigned int)block;
  if ( block->branch_marker_24 == 7 )
  {
    block->last_statement_or_phase_pointer_1c->use_head_1c = use_head_1c;
    return (unsigned int)use_head_1c;
  }
  return result;
}
