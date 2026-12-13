#include "compiler_abi.h"
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int __cdecl statement_record_masks(SdsSourceStatement *statement, SdsBitmapChunk *accumulated_mask, SdsBitmapChunk *block_mask);

unsigned int __cdecl statement_record_masks(
        SdsSourceStatement *statement,
        SdsBitmapChunk *accumulated_mask,
        SdsBitmapChunk *block_mask)
{
  unsigned int result;
  int cleared_index;
  int cleared_record_count;
  int generated_index;
  int generated_record_count;
  SdsBitmapChunk *source;
  unsigned int *generated_chunk;
  unsigned int *cleared_chunk;
  unsigned int *use_record;

  if ( statement->generated_definitions )
  {
    bv_clear(statement->generated_definitions);
    bv_clear(statement->killed_definitions);
  }
  else
  {
    statement->generated_definitions = bv_new(definition_set_bits, 0);
    statement->killed_definitions = bv_new(definition_set_bits, 0);
  }
  result = (unsigned int)statement->first_use;
  for ( use_record = (unsigned int *)result; use_record; use_record = (unsigned int *)*use_record )
  {
    if ( !use_record[3] && use_record[7] )
    {
      for ( generated_chunk = (unsigned int *)use_record[7]; generated_chunk; generated_chunk = (unsigned int *)*generated_chunk )
      {
        generated_record_count = generated_chunk[1];
        for ( generated_index = 0; generated_index < generated_record_count; ++generated_index )
          bv_set(statement->generated_definitions, generated_chunk[generated_index + 2], 1);
      }
      source = *(SdsBitmapChunk **)(use_record[4] + 84);
      bv_or(block_mask, source);
      bv_or(statement->killed_definitions, source);
      for ( cleared_chunk = (unsigned int *)use_record[7]; cleared_chunk; cleared_chunk = (unsigned int *)*cleared_chunk )
      {
        cleared_record_count = cleared_chunk[1];
        for ( cleared_index = 0; cleared_index < cleared_record_count; ++cleared_index )
          bv_set(statement->killed_definitions, cleared_chunk[cleared_index + 2], 0);
      }
      bv_or(accumulated_mask, statement->killed_definitions);
    }
    result = *use_record;
  }
  return result;
}
