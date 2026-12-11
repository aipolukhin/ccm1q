/* 0046d226 statement_record_masks (READ: a statement's record masks from its uses' related chunks) */
#include "ccm1q_raw.h"
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
unsigned int __cdecl statement_record_masks(SdsSourceStatementCandidate *statement, SdsBitmapChunkCandidate *accumulated_mask, SdsBitmapChunkCandidate *block_mask) __asm__("FUN_0046d226");

unsigned int __cdecl statement_record_masks(
        SdsSourceStatementCandidate *statement,
        SdsBitmapChunkCandidate *accumulated_mask,
        SdsBitmapChunkCandidate *block_mask)
{
  unsigned int result; // eax
  int cleared_index; // [esp+10h] [ebp-28h]
  int cleared_record_count; // [esp+14h] [ebp-24h]
  int generated_index; // [esp+1Ch] [ebp-1Ch]
  int generated_record_count; // [esp+20h] [ebp-18h]
  SdsBitmapChunkCandidate *source; // [esp+24h] [ebp-14h]
  _DWORD *generated_chunk; // [esp+28h] [ebp-10h]
  _DWORD *cleared_chunk; // [esp+28h] [ebp-10h]
  _DWORD *use_record; // [esp+30h] [ebp-8h]

  if ( statement->local_record_mask_28 )
  {
    bv_clear(statement->local_record_mask_28);
    bv_clear(statement->local_record_mask_2c);
  }
  else
  {
    statement->local_record_mask_28 = bv_new(definition_set_bits, 0);
    statement->local_record_mask_2c = bv_new(definition_set_bits, 0);
  }
  result = (unsigned int)statement->use_head_1c;
  for ( use_record = (_DWORD *)result; use_record; use_record = (_DWORD *)*use_record )
  {
    if ( !use_record[3] && use_record[7] )
    {
      for ( generated_chunk = (_DWORD *)use_record[7]; generated_chunk; generated_chunk = (_DWORD *)*generated_chunk )
      {
        generated_record_count = generated_chunk[1];
        for ( generated_index = 0; generated_index < generated_record_count; ++generated_index )
          bv_set(statement->local_record_mask_28, generated_chunk[generated_index + 2], 1);
      }
      source = *(SdsBitmapChunkCandidate **)(use_record[4] + 84);
      bv_or(block_mask, source);
      bv_or(statement->local_record_mask_2c, source);
      for ( cleared_chunk = (_DWORD *)use_record[7]; cleared_chunk; cleared_chunk = (_DWORD *)*cleared_chunk )
      {
        cleared_record_count = cleared_chunk[1];
        for ( cleared_index = 0; cleared_index < cleared_record_count; ++cleared_index )
          bv_set(statement->local_record_mask_2c, cleared_chunk[cleared_index + 2], 0);
      }
      bv_or(accumulated_mask, statement->local_record_mask_2c);
    }
    result = *use_record;
  }
  return result;
}
