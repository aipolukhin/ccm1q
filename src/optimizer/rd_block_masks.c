#include "compiler_abi.h"
#include "ir_action_codes.h"
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int __cdecl statement_record_masks(SdsSourceStatement *statement, SdsBitmapChunk *accumulated_mask, SdsBitmapChunk *block_mask);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int __cdecl rd_block_masks(SdsSourceFlowBlock *block, SdsBitmapChunk *accumulated_mask, SdsBitmapChunk *work_mask);

unsigned int __cdecl rd_block_masks(
        SdsSourceFlowBlock *block,
        SdsBitmapChunk *accumulated_mask,
        SdsBitmapChunk *work_mask)
{
  unsigned int result;
  SdsSourceStatement *statement;
  SdsSourceUseRecord *first_use;

  if ( block->generated_definitions )
  {
    bv_clear(block->generated_definitions);
    bv_clear(block->killed_definitions);
  }
  else
  {
    block->generated_definitions = bv_new(definition_set_bits, 0);
    block->killed_definitions = bv_new(definition_set_bits, 0);
  }
  bv_clear(accumulated_mask);
  if ( block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
  {
    first_use = block->statement_tail->first_use;
    block->statement_tail->first_use = 0;
  }
  for ( statement = block->statement_tail; statement; statement = statement->previous )
  {
    statement_record_masks(statement, accumulated_mask, block->killed_definitions);
    bv_cpy(work_mask, statement->generated_definitions);
    bv_sub(work_mask, accumulated_mask);
    bv_or(block->generated_definitions, work_mask);
  }
  bv_sub(block->killed_definitions, block->generated_definitions);
  result = (unsigned int)block;
  if ( block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
  {
    block->statement_tail->first_use = first_use;
    return (unsigned int)first_use;
  }
  return result;
}
