#include "compiler_abi.h"
#include "options_file.h"
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int definition_set_bits;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int (__cdecl *reaching_definitions_block_filter)(unsigned int);
extern unsigned int __cdecl ccm1q_ref_dump_reaching_definitions_sweep(SdsSourceFlowBlock *, int);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern unsigned int alias_definition_index_limit;
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
unsigned int __cdecl rd_solve();

unsigned int __cdecl rd_solve()
{
  int neighbor_index;
  unsigned int bit_index;
  SdsSourceNeighborChunk *chunk;
  SdsBitmapChunk *previous_out;
  SdsSourceFlowBlock *prepared;
  SdsSourceFlowBlock *swept;
  int sweep;
  int changed;

  sweep = 0;
  for ( prepared = ccm1q_flow_tail; prepared; prepared = prepared->next_in_flow_order )
  {
    if ( !reaching_definitions_block_filter || reaching_definitions_block_filter(prepared) )
    {
      if ( prepared->reaching_definitions_in )
      {
        if ( compiler_options.dump_function_passes )
          bv_clear(prepared->reaching_definitions_in);
      }
      else
      {
        prepared->reaching_definitions_in = bv_new(definition_set_bits, 0);
        prepared->reaching_definitions_out = bv_new(definition_set_bits, 0);
      }
      bv_cpy(prepared->reaching_definitions_out, prepared->generated_definitions);
    }
  }
  previous_out = bv_new(definition_set_bits, 0);
  do
  {
    if ( compiler_options.dump_function_passes )
      ccm1q_ref_dump_reaching_definitions_sweep(ccm1q_flow_tail, ++sweep);
    changed = 0;
    for ( swept = ccm1q_flow_tail; swept; swept = swept->next_in_flow_order )
    {
      if ( !reaching_definitions_block_filter || reaching_definitions_block_filter(swept) )
      {
        bv_clear(swept->reaching_definitions_in);
        if ( ccm1q_flow_tail == swept )
        {
          for ( bit_index = 0; alias_definition_index_limit > bit_index; ++bit_index )
            bv_set(swept->reaching_definitions_in, bit_index, 1);
        }
        for ( chunk = swept->neighbor_chunks; chunk; chunk = chunk->next )
        {
          for ( neighbor_index = 0; chunk->count > neighbor_index; ++neighbor_index )
            bv_or(
              swept->reaching_definitions_in,
              *(const SdsBitmapChunk **)(*((unsigned int *)&chunk->first_neighbor + neighbor_index) + 104));
        }
        if ( !changed )
          bv_cpy(previous_out, swept->reaching_definitions_out);
        bv_cpy(swept->reaching_definitions_out, swept->reaching_definitions_in);
        bv_sub(swept->reaching_definitions_out, swept->killed_definitions);
        bv_or(swept->reaching_definitions_out, swept->generated_definitions);
        if ( !changed )
          changed = bv_cmp(previous_out, swept->reaching_definitions_out);
      }
    }
  }
  while ( changed );
  return free_bitmap(previous_out);
}
