/* 00457909 live_out_backward (READ: statement in/out bitmaps backward from the block out) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
unsigned int __cdecl live_out_backward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_00457909");

unsigned int __cdecl live_out_backward(SdsSourceFlowBlockCandidate *block)
{
  SdsSourceStatementCandidate *statement;
  int at_block_end; // [esp+14h] [ebp-4h]

  at_block_end = 1;
  for ( statement = block->last_statement_or_phase_pointer_1c; statement; statement = statement->previous_08 )
  {
    if ( !statement->owner_membership_34 )
    {
      statement->owner_membership_30 = bv_new(membership_set_bits, 0);
      statement->owner_membership_34 = bv_new(membership_set_bits, 0);
    }
    if ( at_block_end )
      bv_cpy(statement->owner_membership_34, block->variable_out_78);
    else
      bv_cpy(statement->owner_membership_34, statement->next_04->owner_membership_30);
    at_block_end = 0;
    bv_cpy(statement->owner_membership_30, statement->owner_membership_34);
    bv_sub(statement->owner_membership_30, statement->secondary_mask_3c);
    bv_or(statement->owner_membership_30, statement->secondary_mask_38);
  }
  return 0;
}
