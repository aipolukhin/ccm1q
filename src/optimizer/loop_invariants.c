#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl report_warning_with_text(char *Format, int);
extern char ccm1q_ref_text_ran_out_of_loop_re[];
extern int current_function_symbol;
extern unsigned int block_set_bits;
extern int block_ordinal_count;
extern unsigned int definition_set_bits;
extern unsigned int definition_count;
extern unsigned int *__cdecl clear_pair(unsigned int *);
extern int ccm1q_ref_list;
extern int loop_definitions_worklist;
extern int invariant_queue;
extern int temporary_invariant_queue;
extern int ccm1q_ref_membership;
extern int __cdecl mark_items_one(int);
extern int __cdecl requeue_def_class_one(int);
extern int __cdecl queue_by_def_class(int);
extern int __cdecl is_only_def(int);
extern int __cdecl relation_covers(SdsSourceFlowBlock *first);
extern int __cdecl item_tree(int);
extern int __cdecl expression_has_division_or_remainder(SdsExpression *);
extern int __cdecl live_at_exit(unsigned int *);
extern int __cdecl unlink_block_list(unsigned int *, int);
extern int __cdecl append_block_list(unsigned int *, int);
extern int __cdecl uses_covered(int);
extern int __cdecl is_simple_address(int);
extern int __cdecl add_preheader(int *, int *);
extern int invariant_analysis_first_block;
extern int __cdecl move_invariant(unsigned int *, unsigned int *);
extern int __cdecl move_invar_temp(unsigned int *, unsigned int *);
extern int __cdecl lv_solve_loop(int, int);
extern int __cdecl rd_solve_loop(int, int);
extern unsigned int __cdecl dump_blocks(int);
int __cdecl loop_invariants(int loop_record);

int __cdecl loop_invariants(int loop_record)
{
  int result;
  SdsExpression *invariant_expression;
  unsigned int *invariant;
  unsigned int *temp_invariant;
  SdsExpression *candidate_tree;
  int temp_candidate;
  int temp_next;
  int candidate;
  int candidate_next;
  int moved_any;
  int temp_moved;
  int drained;
  int drained_next;
  int requeued;
  int requeue_index;
  int member_index;
  unsigned int *member_chunk;
  unsigned int *requeue_chunk;
  unsigned int *preheader;

  if ( block_set_bits <= block_ordinal_count || definition_set_bits <= definition_count )
    return report_warning_with_text(ccm1q_ref_text_ran_out_of_loop_re, current_function_symbol + 48);
  clear_pair(&ccm1q_ref_list);
  clear_pair(&loop_definitions_worklist);
  clear_pair(&invariant_queue);
  clear_pair(&temporary_invariant_queue);
  ccm1q_ref_membership = loop_record;
  mark_items_one(*(unsigned int *)(loop_record + 12));
  for ( member_chunk = *(unsigned int **)(loop_record + 16); member_chunk; member_chunk = (unsigned int *)*member_chunk )
  {
    for ( member_index = 0; (signed int)member_chunk[1] > (signed int)member_index; ++member_index )
      mark_items_one(member_chunk[member_index + 2]);
  }
  requeue_def_class_one(*(unsigned int *)(loop_record + 12));
  result = *(unsigned int *)(loop_record + 16);
  for ( requeue_chunk = (unsigned int *)result; requeue_chunk; requeue_chunk = (unsigned int *)*requeue_chunk )
  {
    for ( requeue_index = 0; (signed int)requeue_chunk[1] > (signed int)requeue_index; ++requeue_index )
      requeue_def_class_one(requeue_chunk[requeue_index + 2]);
    result = *requeue_chunk;
  }
  if ( loop_definitions_worklist )
  {
    do
    {
      drained = loop_definitions_worklist;
      result = (int)clear_pair(&loop_definitions_worklist);
      requeued = 0;
      while ( drained )
      {
        drained_next = *(unsigned int *)(drained + 64);
        requeued |= queue_by_def_class(drained);
        result = drained_next;
        drained = drained_next;
      }
    }
    while ( requeued && loop_definitions_worklist );
  }
  if ( ccm1q_ref_list )
  {
    do
    {
      moved_any = 0;
      for ( candidate = ccm1q_ref_list; candidate; candidate = candidate_next )
      {
        candidate_next = *(unsigned int *)(candidate + 64);
        if ( *(unsigned char *)(candidate + 72) == 2 )
        {
          if ( relation_covers(*(SdsSourceFlowBlock **)(candidate + 12))
            || (invariant_expression = (SdsExpression *)item_tree(candidate), !expression_has_division_or_remainder(invariant_expression)) && !live_at_exit((unsigned int *)candidate) )
          {
            if ( is_only_def(candidate) )
              *(unsigned char *)(candidate + 72) = 4;
          }
        }
        if ( *(unsigned char *)(candidate + 72) == 4 && uses_covered(candidate) )
        {
          moved_any = 1;
          *(unsigned char *)(candidate + 72) = 5;
          unlink_block_list(&ccm1q_ref_list, candidate);
          append_block_list(&invariant_queue, candidate);
        }
      }
    }
    while ( moved_any && ccm1q_ref_list );
    do
    {
      temp_moved = 0;
      result = ccm1q_ref_list;
      for ( temp_candidate = ccm1q_ref_list; temp_candidate; temp_candidate = temp_next )
      {
        temp_next = *(unsigned int *)(temp_candidate + 64);
        candidate_tree = (SdsExpression *)item_tree(temp_candidate);
        if ( definition_set_bits > definition_count
          && (*(unsigned char *)(temp_candidate + 72) == 2 || *(unsigned char *)(temp_candidate + 72) == 4)
          && !is_simple_address(candidate_tree->high_word_or_right)
          && !expression_has_division_or_remainder(candidate_tree)
          && uses_covered(temp_candidate) )
        {
          temp_moved = 1;
          *(unsigned char *)(temp_candidate + 72) = 5;
          unlink_block_list(&ccm1q_ref_list, temp_candidate);
          append_block_list(&temporary_invariant_queue, temp_candidate);
        }
        result = temp_next;
      }
    }
    while ( temp_moved && ccm1q_ref_list );
  }
  if ( invariant_queue || temporary_invariant_queue )
  {
    result = add_preheader((int *)invariant_analysis_first_block, (int *)ccm1q_ref_membership);
    preheader = (unsigned int *)result;
    if ( result )
    {
      for ( invariant = (unsigned int *)invariant_queue; invariant; invariant = (unsigned int *)invariant[16] )
        move_invariant(preheader, invariant);
      for ( temp_invariant = (unsigned int *)temporary_invariant_queue; definition_set_bits > definition_count && temp_invariant; temp_invariant = (unsigned int *)temp_invariant[16] )
        move_invar_temp(preheader, temp_invariant);
      lv_solve_loop(ccm1q_ref_membership, (int)preheader);
      rd_solve_loop(ccm1q_ref_membership, (int)preheader);
      result = compiler_options.dump_function_passes;
      if ( compiler_options.dump_function_passes )
        return dump_blocks(invariant_analysis_first_block);
    }
  }
  return result;
}
