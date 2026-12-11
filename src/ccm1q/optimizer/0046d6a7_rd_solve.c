/* 0046d6a7 rd_solve (READ: rd_propagate's solver: block record in/out sets (+0x64/+0x68) swept to the least fixed point (in: predecessors' outs; out: in without +0x70 with +0x6c)) */
#include "ccm1q_raw.h"
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern int (__cdecl *ccm1q_ref_004b8c24)(_DWORD) __asm__("DAT_004b8c24");
extern _DWORD __cdecl ccm1q_ref_0046da71(SdsSourceFlowBlockCandidate *, int) __asm__("FUN_0046da71");
extern unsigned int __cdecl bv_set(SdsBitmapChunkCandidate *head, unsigned int bit_index, int nonzero_value) __asm__("FUN_00410dff");
extern unsigned int ccm1q_ref_004bd658 __asm__("DAT_004bd658");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
unsigned int __cdecl rd_solve() __asm__("FUN_0046d6a7");

unsigned int __cdecl rd_solve()
{
  int neighbor_index; // [esp+Ch] [ebp-24h]
  unsigned int bit_index; // [esp+10h] [ebp-20h]
  SdsSourceNeighborChunkCandidate *chunk; // [esp+14h] [ebp-1Ch]
  SdsBitmapChunkCandidate *previous_out; // [esp+20h] [ebp-10h]
  SdsSourceFlowBlockCandidate *prepared; // [esp+24h] [ebp-Ch]
  SdsSourceFlowBlockCandidate *swept; // [esp+24h] [ebp-Ch]
  int sweep; // [esp+28h] [ebp-8h]
  int changed; // [esp+2Ch] [ebp-4h]

  sweep = 0;
  for ( prepared = ccm1q_flow_tail; prepared; prepared = prepared->next_in_global_flow_chain_40 )
  {
    if ( !ccm1q_ref_004b8c24 || ccm1q_ref_004b8c24(prepared) )
    {
      if ( prepared->record_in_64 )
      {
        if ( opt_5b_function_dump )
          bv_clear(prepared->record_in_64);
      }
      else
      {
        prepared->record_in_64 = bv_new(definition_set_bits, 0);
        prepared->record_out_68 = bv_new(definition_set_bits, 0);
      }
      bv_cpy(prepared->record_out_68, prepared->record_mask_6c);
    }
  }
  previous_out = bv_new(definition_set_bits, 0);
  do
  {
    if ( opt_5b_function_dump )
      ccm1q_ref_0046da71(ccm1q_flow_tail, ++sweep);
    changed = 0;
    for ( swept = ccm1q_flow_tail; swept; swept = swept->next_in_global_flow_chain_40 )
    {
      if ( !ccm1q_ref_004b8c24 || ccm1q_ref_004b8c24(swept) )
      {
        bv_clear(swept->record_in_64);
        if ( ccm1q_flow_tail == swept )
        {
          for ( bit_index = 0; ccm1q_ref_004bd658 > bit_index; ++bit_index )
            bv_set(swept->record_in_64, bit_index, 1);
        }
        for ( chunk = swept->neighbor_chunks_60; chunk; chunk = chunk->next )
        {
          for ( neighbor_index = 0; chunk->count > neighbor_index; ++neighbor_index )
            bv_or(
              swept->record_in_64,
              *(const SdsBitmapChunkCandidate **)(*((_DWORD *)&chunk->first_neighbor_08 + neighbor_index) + 104));
        }
        if ( !changed )
          bv_cpy(previous_out, swept->record_out_68);
        bv_cpy(swept->record_out_68, swept->record_in_64);
        bv_sub(swept->record_out_68, swept->record_mask_70);
        bv_or(swept->record_out_68, swept->record_mask_6c);
        if ( !changed )
          changed = bv_cmp(previous_out, swept->record_out_68);
      }
    }
  }
  while ( changed );
  return free_bitmap(previous_out);
}
