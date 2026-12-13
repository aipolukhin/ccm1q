#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "tail_merging.h"
#include "memory_options.h"
#include "options_file.h"

unsigned int *find_block_predecessors(unsigned int *first_block);
int poll_break(void);
extern int poll_break_counter;
extern SdsTailMergeGroup *tail_match_groups;
extern int tail_match_svstk;
int lib_printf(const char *const Format, ...);
extern char str_opt_tail_finding_matches[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char tail_merge_candidates_trace_end[];
int lib_fflush(FILE *Stream);
extern char str_opt_tail_pre_merging[];
extern int tail_merged_flag;
SdsSourceFlowBlock *split_tail(SdsSourceFlowBlock *, SdsAction *);
extern char str_opt_tail_new_branch_point[];
extern char tail_split_branch_arrow[];
extern char tail_split_branch_separator[];
extern char tail_split_trace_end[];
int redirect_tail(int, int, int);
extern char str_opt_tail_using_new_branch_point[];
extern char tail_redirect_branch_separator[];
extern char tail_redirect_branch_arrow[];
extern char tail_redirect_trace_end[];
extern char str_opt_tail_post_merging_changes[];
unsigned int dump_blocks(unsigned int *);
int vfree(char *, unsigned int);
extern SdsVirtualPool *tail_merge_pool;
int opt_tail(unsigned int *first_block)
{
  int unmatchable_exit;
  unsigned int split_count;
  int branch_point;
  SdsTailMatch *match;
  SdsSourceFlowBlock *second_pred;
  SdsTailMatch extent;
  int other_count;
  int other_index;
  unsigned int first_number;
  SdsSourceNeighborChunk *other_chunk;
  SdsSourceFlowBlock *first_pred;
  char first_exit;
  SdsTailMatch best_extent;
  int chunk_count;
  int pred_index;
  unsigned int pool_mark;
  SdsSourceNeighborChunk *pred_chunk;
  SdsTailMergeGroup *group;
  SdsSourceFlowBlock *block;
  int block_number;
  int changes;

  block_number = 0;
  changes = 0;
  for ( block = (SdsSourceFlowBlock *)first_block; block; block = block->next )
    block->block_number = ++block_number;
  if ( !compiler_options.merge_common_block_tails )
    return changes;
  find_block_predecessors(first_block);
  for ( block = (SdsSourceFlowBlock *)first_block; block; block = block->next )
  {
    if ( (unsigned int)++poll_break_counter >= 0xA )
      poll_break();
    if ( block->block_number && block->neighbor_chunks && block->neighbor_chunks->count >= 2u )
    {
      pool_mark = (unsigned int)allocate_tail_merge_group();
      tail_match_groups = 0;
      tail_match_svstk = 0;
      if ( compiler_options.dump_function_passes )
      {
        lib_printf(str_opt_tail_finding_matches);
        print_hex_word(&debug_output_file, (int)block);
        lib_printf(tail_merge_candidates_trace_end);
        lib_fflush(&debug_output_file);
      }
      for ( pred_chunk = block->neighbor_chunks; pred_chunk; pred_chunk = pred_chunk->next )
      {
        chunk_count = pred_chunk->count;
        for ( pred_index = 0; pred_index < chunk_count; ++pred_index )
        {
          first_pred = pred_chunk->neighbors[pred_index];
          if ( first_pred && first_pred != block )
          {
            first_exit = first_pred->branch_kind;
            unmatchable_exit = first_exit != SDS_BRANCH_JUMP && first_exit != SDS_BRANCH_FALL_THROUGH
                           && first_exit != SDS_BRANCH_RETURN_VALUE && first_exit != SDS_BRANCH_RETURN_MEMORY;
            if ( !unmatchable_exit && (first_pred->flags & SDS_BLOCK_FOLDED_EXIT) == 0 )
            {
              best_extent.action_count = 0;
              first_number = first_pred->block_number;
              for ( other_chunk = block->neighbor_chunks; other_chunk; other_chunk = other_chunk->next )
              {
                other_count = other_chunk->count;
                for ( other_index = 0; other_index < other_count; ++other_index )
                {
                  second_pred = other_chunk->neighbors[other_index];
                  if ( second_pred )
                  {
                    if ( second_pred != block && second_pred->block_number > first_number )
                    {
                      find_extent(&extent, first_pred, second_pred);
                      if ( extent.action_count )
                      {
                        if ( best_extent.action_count < extent.action_count || best_extent.action_count == extent.action_count && best_extent.second.block_number < extent.second.block_number )
                          best_extent = extent;
                      }
                    }
                  }
                }
              }
              if ( best_extent.action_count )
                record_tail_match(&best_extent);
            }
          }
        }
      }
      if ( compiler_options.dump_function_passes )
        lib_printf(str_opt_tail_pre_merging);
      if ( tail_match_groups )
      {
        changes |= 1u;
        if ( tail_match_svstk )
          tail_merged_flag |= 1u;
      }
      for ( group = tail_match_groups; group; group = group->next )
      {
        split_count = 0;
        for ( match = group->matches; match; match = match->next )
        {
          if ( match->action_count != split_count )
          {
            branch_point = (int)split_tail(match->second.block, match->second.split_action);
            split_count = match->action_count;
            if ( compiler_options.dump_function_passes )
            {
              lib_printf(str_opt_tail_new_branch_point, split_count);
              print_hex_word(&debug_output_file, (int)match->second.block);
              lib_printf(tail_split_branch_arrow);
              print_hex_word(&debug_output_file, branch_point);
              lib_printf(tail_split_branch_separator);
              print_hex_word(&debug_output_file, (int)match->second.split_action);
              lib_printf(tail_split_trace_end);
              lib_fflush(&debug_output_file);
            }
          }
          redirect_tail((int)match->first.block, (int)match->first.split_action, branch_point);
          if ( compiler_options.dump_function_passes )
          {
            lib_printf(str_opt_tail_using_new_branch_point, split_count);
            print_hex_word(&debug_output_file, (int)match->first.block);
            lib_printf(tail_redirect_branch_separator);
            print_hex_word(&debug_output_file, (int)match->first.split_action);
            lib_printf(tail_redirect_branch_arrow);
            print_hex_word(&debug_output_file, branch_point);
            lib_printf(tail_redirect_trace_end);
            lib_fflush(&debug_output_file);
          }
        }
      }
      if ( compiler_options.dump_function_passes )
      {
        lib_printf(str_opt_tail_post_merging_changes, changes);
        if ( tail_match_groups )
          dump_blocks(first_block);
      }
      vfree((char *)tail_merge_pool, pool_mark);
    }
  }
  return changes;
}
