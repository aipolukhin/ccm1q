#include "compiler_abi.h"
#include "options_file.h"
extern unsigned int *__cdecl find_block_predecessors(unsigned int *first_block);
extern int poll_break();
extern int poll_break_counter;
extern int *__cdecl allocate_tail_merge_group(int *pool_mark);
extern int tail_match_groups;
extern int tail_match_svstk;
extern int lib_printf(const char *const Format, ...);
extern char str_opt_tail_finding_matches[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char tail_merge_candidates_trace_end[];
extern int __cdecl lib_fflush(FILE *Stream);
extern void *__cdecl find_extent(void *, int, int);
extern int __cdecl record_tail_match(unsigned int *);
extern char str_opt_tail_pre_merging[];
extern int tail_merged_flag;
extern int __cdecl split_tail(int, int);
extern char str_opt_tail_new_branch_point[];
extern char tail_split_branch_arrow[];
extern char tail_split_branch_separator[];
extern char tail_split_trace_end[];
extern int __cdecl redirect_tail(int, int, int);
extern char str_opt_tail_using_new_branch_point[];
extern char tail_redirect_branch_separator[];
extern char tail_redirect_branch_arrow[];
extern char tail_redirect_trace_end[];
extern char str_opt_tail_post_merging_changes[];
extern unsigned int __cdecl dump_blocks(unsigned int *);
extern int __cdecl vfree(char *, unsigned int);
extern void *ccm1q_ref_tail_merge_pool;
int __cdecl opt_tail(unsigned int *first_block);

int __cdecl opt_tail(unsigned int *first_block)
{
  unsigned char extent_buffer[32];
  int unmatchable_exit;
  unsigned int *match_record;
  int split_count;
  int branch_point;
  unsigned int *match;
  int *second_pred;
  unsigned int extent[8];
  int other_count;
  int other_index;
  unsigned int first_number;
  int **other_chunk;
  int *first_pred;
  char first_exit;
  unsigned int best_extent[8];
  int chunk_count;
  int pred_index;
  int join;
  unsigned int pool_mark;
  int **pred_chunk;
  unsigned int *group;
  int block;
  int block_number;
  int changes;

  block_number = 0;
  changes = 0;
  for ( block = (int)first_block; block; block = *(unsigned int *)block )
    *(unsigned int *)(block + 56) = ++block_number;
  if ( !compiler_options.merge_common_block_tails )
    return changes;
  find_block_predecessors(first_block);
  for ( block = (int)first_block; block; block = *(unsigned int *)block )
  {
    if ( (unsigned int)++poll_break_counter >= 0xA )
      poll_break();
    join = block;
    if ( *(unsigned int *)(block + 56) && *(unsigned int *)(join + 96) && *(unsigned short *)(*(unsigned int *)(join + 96) + 4) >= 2u )
    {
      allocate_tail_merge_group((int *)&pool_mark);
      tail_match_groups = 0;
      tail_match_svstk = 0;
      if ( compiler_options.dump_function_passes )
      {
        lib_printf(str_opt_tail_finding_matches);
        print_hex_word(&debug_output_file, block);
        lib_printf(tail_merge_candidates_trace_end);
        lib_fflush(&debug_output_file);
      }
      for ( pred_chunk = *(int ***)(join + 96); pred_chunk; pred_chunk = (int **)*pred_chunk )
      {
        chunk_count = *((unsigned short *)pred_chunk + 2);
        for ( pred_index = 0; pred_index < chunk_count; ++pred_index )
        {
          first_pred = pred_chunk[pred_index + 2];
          if ( first_pred && first_pred != (int *)block )
          {
            first_exit = *((unsigned char *)first_pred + 36);
            unmatchable_exit = first_exit != 2 && first_exit != 1 && first_exit != 4 && first_exit != 6;
            if ( !unmatchable_exit && (*((unsigned char *)first_pred + 6) & 1) == 0 )
            {
              best_extent[1] = 0;
              first_number = first_pred[14];
              for ( other_chunk = *(int ***)(block + 96); other_chunk; other_chunk = (int **)*other_chunk )
              {
                other_count = *((unsigned short *)other_chunk + 2);
                for ( other_index = 0; other_index < other_count; ++other_index )
                {
                  second_pred = other_chunk[other_index + 2];
                  if ( second_pred )
                  {
                    if ( second_pred != (int *)block && second_pred[14] > first_number )
                    {
                      ccm_copy_bytes_forward(extent, find_extent(extent_buffer, (int)first_pred, (int)second_pred), sizeof(extent));
                      if ( extent[1] )
                      {
                        if ( best_extent[1] < extent[1] || best_extent[1] == extent[1] && best_extent[7] < extent[7] )
                          ccm_copy_bytes_forward(best_extent, extent, sizeof(best_extent));
                      }
                    }
                  }
                }
              }
              if ( best_extent[1] )
                record_tail_match(best_extent);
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
      for ( group = (unsigned int *)tail_match_groups; group; group = (unsigned int *)*group )
      {
        split_count = 0;
        for ( match = (unsigned int *)group[2]; match; match = (unsigned int *)*match )
        {
          match_record = match;
          if ( match[1] != split_count )
          {
            branch_point = split_tail(match_record[5], match_record[6]);
            split_count = match_record[1];
            if ( compiler_options.dump_function_passes )
            {
              lib_printf(str_opt_tail_new_branch_point, split_count);
              print_hex_word(&debug_output_file, match_record[5]);
              lib_printf(tail_split_branch_arrow);
              print_hex_word(&debug_output_file, branch_point);
              lib_printf(tail_split_branch_separator);
              print_hex_word(&debug_output_file, match_record[6]);
              lib_printf(tail_split_trace_end);
              lib_fflush(&debug_output_file);
            }
          }
          redirect_tail(match_record[2], match_record[3], branch_point);
          if ( compiler_options.dump_function_passes )
          {
            lib_printf(str_opt_tail_using_new_branch_point, split_count);
            print_hex_word(&debug_output_file, match_record[2]);
            lib_printf(tail_redirect_branch_separator);
            print_hex_word(&debug_output_file, match_record[3]);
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
      vfree((char *)ccm1q_ref_tail_merge_pool, pool_mark);
    }
  }
  return changes;
}
