#include "compiler_abi.h"
#include "ir_action_codes.h"
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern void __cdecl statement_owner_masks(SdsSourceStatement *statement, SdsBitmapChunk *first_accumulated_mask, SdsBitmapChunk *second_accumulated_mask);
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int __cdecl lv_block_masks(SdsSourceFlowBlock *block, SdsBitmapChunk *first_accumulated_mask, SdsBitmapChunk *second_accumulated_mask, SdsBitmapChunk *work_mask);

unsigned int __cdecl lv_block_masks(
        SdsSourceFlowBlock *block,
        SdsBitmapChunk *first_accumulated_mask,
        SdsBitmapChunk *second_accumulated_mask,
        SdsBitmapChunk *work_mask)
{
  unsigned int result;
  SdsSourceStatement *statement;
  SdsSourceUseRecord *first_use;

  if ( block->live_kill )
  {
    bv_clear(block->live_kill);
    bv_clear(block->live_gen);
  }
  else
  {
    block->live_kill = bv_new(membership_set_bits, 0);
    block->live_gen = bv_new(membership_set_bits, 0);
  }
  bv_clear(first_accumulated_mask);
  bv_clear(second_accumulated_mask);
  if ( block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
  {
    first_use = block->statement_tail->first_use;
    block->statement_tail->first_use = 0;
  }
  for ( statement = block->first_statement; statement; statement = statement->next )
  {
    statement_owner_masks(statement, first_accumulated_mask, second_accumulated_mask);
    bv_cpy(work_mask, statement->live_kill);
    bv_sub(work_mask, first_accumulated_mask);
    bv_or(block->live_kill, work_mask);
    bv_cpy(work_mask, statement->live_gen);
    bv_sub(work_mask, second_accumulated_mask);
    bv_or(block->live_gen, work_mask);
  }
  result = (unsigned int)block;
  if ( block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
  {
    block->statement_tail->first_use = first_use;
    return (unsigned int)first_use;
  }
  return result;
}
