#include "compiler_abi.h"
#include "options_file.h"
#include "ir_action_codes.h"
extern SdsSourceFlowBlock *ccm1q_flow_tail;
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern SdsBitmapChunk *__cdecl bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int membership_set_bits;
extern int (__cdecl *liveness_block_filter)(unsigned int);
extern unsigned int __cdecl ccm1q_ref_dump_live_variables_sweep(SdsSourceFlowBlock *, int);
extern SdsSourceFlowBlock *ccm1q_flow_head;
extern void __cdecl bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern int __cdecl bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
extern int __cdecl free_bitmap(SdsBitmapChunk *bitmap);
int __cdecl lv_solve();

int __cdecl lv_solve()
{
  int target_count;
  int target_index;
  SdsBitmapChunk *out_set;
  SdsSourceBranchTargetChunk *chunk;
  SdsSourceFlowBlock *swept_block;
  SdsBitmapChunk *previous_in;
  SdsSourceFlowBlock *prepared;
  SdsSourceFlowBlock *swept;
  int sweep;
  int changed;

  sweep = 0;
  for ( prepared = ccm1q_flow_tail; prepared; prepared = prepared->next_in_flow_order )
  {
    if ( !liveness_block_filter || liveness_block_filter(prepared) )
    {
      if ( prepared->live_in )
      {
        bv_clear(prepared->live_in);
        bv_clear(prepared->live_out);
      }
      else
      {
        prepared->live_in = bv_new(membership_set_bits, 0);
        prepared->live_out = bv_new(membership_set_bits, 0);
      }
    }
  }
  previous_in = bv_new(membership_set_bits, 0);
  do
  {
    if ( compiler_options.dump_function_passes )
      ccm1q_ref_dump_live_variables_sweep(ccm1q_flow_tail, ++sweep);
    changed = 0;
    for ( swept = ccm1q_flow_head; swept; swept = swept->next_in_reverse_flow_order )
    {
      if ( !liveness_block_filter || liveness_block_filter(swept) )
      {
        swept_block = swept;
        switch ( swept->branch_kind )
        {
          case SDS_BRANCH_NONE:
            bv_clear(swept->live_out);
            break;
          case SDS_BRANCH_FALL_THROUGH:
            if ( swept->next )
              bv_cpy(swept->live_out, swept->next->live_in);
            else
              bv_clear(swept->live_out);
            swept_block = swept;
            break;
          case SDS_BRANCH_JUMP:
          case SDS_BRANCH_RETURN_VALUE:
          case SDS_BRANCH_RETURN_MEMORY:
          case SDS_BRANCH_JUMP_WITH_CONDITION:
            bv_cpy(swept->live_out, swept->branch_target->live_in);
            swept_block = swept;
            break;
          case SDS_BRANCH_CONDITIONAL:
            bv_cpy(swept->live_out, swept->branch_target->live_in);
            if ( swept->next )
              bv_or(swept->live_out, swept->next->live_in);
            swept_block = swept;
            break;
          case SDS_BRANCH_SWITCH:
            out_set = swept->live_out;
            bv_cpy(out_set, swept->branch_target->live_in);
            for ( chunk = swept->case_table->targets; chunk; chunk = chunk->next )
            {
              target_count = chunk->count;
              for ( target_index = 0; target_count > target_index; ++target_index )
                bv_or(
                  out_set,
                  *(const SdsBitmapChunk **)(*((unsigned int *)&chunk->first_target + 2 * target_index) + 116));
            }
            swept_block = swept;
            break;
          default:
            break;
        }
        if ( !changed )
          bv_cpy(previous_in, swept_block->live_in);
        bv_cpy(swept_block->live_in, swept_block->live_out);
        bv_sub(swept_block->live_in, swept_block->live_kill);
        bv_or(swept_block->live_in, swept_block->live_gen);
        if ( !changed )
          changed = bv_cmp(previous_in, swept_block->live_in);
      }
    }
  }
  while ( changed );
  return free_bitmap(previous_in);
}
