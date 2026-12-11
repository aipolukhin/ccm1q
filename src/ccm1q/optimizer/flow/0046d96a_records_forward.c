/* 0046d96a records_forward (READ: statement record bitmaps forward from the block in) */
#include "ccm1q_raw.h"
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
unsigned int __cdecl records_forward(SdsSourceFlowBlockCandidate *block) __asm__("FUN_0046d96a");

unsigned int __cdecl records_forward(SdsSourceFlowBlockCandidate *block)
{
  unsigned int result; // eax
  SdsSourceStatementCandidate *statement; // [esp+Ch] [ebp-Ch]
  SdsSourceStatementCandidate *current_statement; // [esp+10h] [ebp-8h]
  int first_statement; // [esp+14h] [ebp-4h]

  first_statement = 1;
  result = (unsigned int)block->statement_head_18;
  for ( current_statement = (SdsSourceStatementCandidate *)result; current_statement; current_statement = (SdsSourceStatementCandidate *)result )
  {
    statement = current_statement;
    if ( !current_statement->related_record_mask_24 )
    {
      statement = current_statement;
      current_statement->related_record_mask_20 = bv_new(definition_set_bits, 0);
      current_statement->related_record_mask_24 = bv_new(definition_set_bits, 0);
    }
    if ( first_statement )
      bv_cpy(statement->related_record_mask_20, block->record_in_64);
    else
      bv_cpy(statement->related_record_mask_20, statement->previous_08->related_record_mask_24);
    first_statement = 0;
    bv_cpy(statement->related_record_mask_24, statement->related_record_mask_20);
    bv_sub(statement->related_record_mask_24, statement->local_record_mask_2c);
    bv_or(statement->related_record_mask_24, statement->local_record_mask_28);
    result = (unsigned int)current_statement->next_04;
  }
  return result;
}
