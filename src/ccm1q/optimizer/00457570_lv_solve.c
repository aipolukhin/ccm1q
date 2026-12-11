/* 00457570 lv_solve (READ: lv_propagate/lv_solve_loop's solver: block variable in/out sets (+0x74/+0x78) swept backward to the least fixed point by branch marker successors) */
#include "ccm1q_raw.h"
extern SdsSourceFlowBlockCandidate *ccm1q_flow_tail __asm__("DAT_004bdba4");
extern void __cdecl bv_clear(SdsBitmapChunkCandidate *destination) __asm__("FUN_004115d5");
extern SdsBitmapChunkCandidate *__cdecl bv_new(unsigned int bit_extent, int fill_ones) __asm__("FUN_00410af0");
extern unsigned int membership_set_bits __asm__("DAT_004bd640");
extern int (__cdecl *ccm1q_ref_004b8748)(_DWORD) __asm__("DAT_004b8748");
extern _DWORD __cdecl ccm1q_ref_00457a10(SdsSourceFlowBlockCandidate *, int) __asm__("FUN_00457a10");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern SdsSourceFlowBlockCandidate *ccm1q_flow_head __asm__("DAT_004bdba0");
extern void __cdecl bv_cpy(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004113a6");
extern void __cdecl bv_or(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_004111ef");
extern void __cdecl bv_sub(SdsBitmapChunkCandidate *destination, const SdsBitmapChunkCandidate *source) __asm__("FUN_0041105a");
extern int __cdecl bv_cmp(const SdsBitmapChunkCandidate *first, const SdsBitmapChunkCandidate *second) __asm__("FUN_00411463");
extern int __cdecl free_bitmap(SdsBitmapChunkCandidate *bitmap) __asm__("FUN_00411636");
int __cdecl lv_solve() __asm__("FUN_00457570");

int __cdecl lv_solve()
{
  int target_count; // [esp+14h] [ebp-28h]
  int target_index; // [esp+18h] [ebp-24h]
  SdsBitmapChunkCandidate *out_set; // [esp+1Ch] [ebp-20h]
  SdsSourceBranchTargetChunkCandidate *chunk; // [esp+24h] [ebp-18h]
  SdsSourceFlowBlockCandidate *swept_block; // [esp+28h] [ebp-14h]
  SdsBitmapChunkCandidate *previous_in; // [esp+2Ch] [ebp-10h]
  SdsSourceFlowBlockCandidate *prepared; // [esp+30h] [ebp-Ch]
  SdsSourceFlowBlockCandidate *swept; // [esp+30h] [ebp-Ch]
  int sweep; // [esp+34h] [ebp-8h]
  int changed; // [esp+38h] [ebp-4h]

  sweep = 0;
  for ( prepared = ccm1q_flow_tail; prepared; prepared = prepared->next_in_global_flow_chain_40 )
  {
    if ( !ccm1q_ref_004b8748 || ccm1q_ref_004b8748(prepared) )
    {
      if ( prepared->variable_in_74 )
      {
        bv_clear(prepared->variable_in_74);
        bv_clear(prepared->variable_out_78);
      }
      else
      {
        prepared->variable_in_74 = bv_new(membership_set_bits, 0);
        prepared->variable_out_78 = bv_new(membership_set_bits, 0);
      }
    }
  }
  previous_in = bv_new(membership_set_bits, 0);
  do
  {
    if ( opt_5b_function_dump )
      ccm1q_ref_00457a10(ccm1q_flow_tail, ++sweep);
    changed = 0;
    for ( swept = ccm1q_flow_head; swept; swept = swept->next_in_reverse_flow_chain_44 )
    {
      if ( !ccm1q_ref_004b8748 || ccm1q_ref_004b8748(swept) )
      {
        swept_block = swept;
        switch ( swept->branch_marker_24 )
        {
          case 0u:
            bv_clear(swept->variable_out_78);
            break;
          case 1u:
            if ( swept->next )
              bv_cpy(swept->variable_out_78, swept->next->variable_in_74);
            else
              bv_clear(swept->variable_out_78);
            swept_block = swept;
            break;
          case 2u:
          case 4u:
          case 6u:
          case 7u:
            bv_cpy(swept->variable_out_78, swept->branch_target_28->variable_in_74);
            swept_block = swept;
            break;
          case 3u:
            bv_cpy(swept->variable_out_78, swept->branch_target_28->variable_in_74);
            if ( swept->next )
              bv_or(swept->variable_out_78, swept->next->variable_in_74);
            swept_block = swept;
            break;
          case 5u:
            out_set = swept->variable_out_78;
            bv_cpy(out_set, swept->branch_target_28->variable_in_74);
            for ( chunk = swept->branch_table_34->targets_04; chunk; chunk = chunk->next )
            {
              target_count = chunk->count;
              for ( target_index = 0; target_count > target_index; ++target_index )
                bv_or(
                  out_set,
                  *(const SdsBitmapChunkCandidate **)(*((_DWORD *)&chunk->first_target_0c + 2 * target_index) + 116));
            }
            swept_block = swept;
            break;
          default:
            break;
        }
        if ( !changed )
          bv_cpy(previous_in, swept_block->variable_in_74);
        bv_cpy(swept_block->variable_in_74, swept_block->variable_out_78);
        bv_sub(swept_block->variable_in_74, swept_block->secondary_mask_80);
        bv_or(swept_block->variable_in_74, swept_block->secondary_mask_7c);
        if ( !changed )
          changed = bv_cmp(previous_in, swept_block->variable_in_74);
      }
    }
  }
  while ( changed );
  return free_bitmap(previous_in);
}
