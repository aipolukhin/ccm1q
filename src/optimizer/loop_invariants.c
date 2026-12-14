#include "compiler_abi.h"
#include "expression_splitting.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"
#include "flow_lists.h"
#include "options_file.h"
#include "symbol_lookup.h"

extern char loop_resource_limit_warning[];
extern unsigned int block_set_bits;
extern int block_ordinal_count;
extern unsigned int definition_set_bits;
extern unsigned int definition_count;
unsigned int *clear_pair(unsigned int *);
extern SdsInvariantQueue invariant_candidate_list;
extern SdsInvariantQueue loop_definitions_worklist;
extern SdsInvariantQueue invariant_queue;
extern SdsInvariantQueue temporary_invariant_queue;
extern SdsLoopRecord *current_invariant_loop;
int is_only_def(SdsSourceStatement *item);
int relation_covers(SdsSourceFlowBlock *first);
int expression_has_division_or_remainder(SdsExpression *);
int live_at_exit(unsigned int *);
int uses_covered(const SdsSourceStatement *definition);
int add_preheader(SdsSourceFlowBlock *, SdsLoopRecord *);

void loop_invariants(SdsLoopRecord *loop)
{
  if ( block_set_bits <= (unsigned int)block_ordinal_count || definition_set_bits <= definition_count )
  {
    report_warning_with_text(loop_resource_limit_warning, current_function_symbol->name);
    return;
  }

  clear_pair((unsigned int *)&invariant_candidate_list);
  clear_pair((unsigned int *)&loop_definitions_worklist);
  clear_pair((unsigned int *)&invariant_queue);
  clear_pair((unsigned int *)&temporary_invariant_queue);
  current_invariant_loop = loop;

  mark_items_one(loop->entry_block);
  for ( const SdsLoopMembers *members = loop->members; members; members = members->next )
    for ( unsigned int index = 0; index < members->count; ++index )
      mark_items_one(members->blocks[index]);

  requeue_def_class_one(loop->entry_block);
  for ( const SdsLoopMembers *members = loop->members; members; members = members->next )
    for ( unsigned int index = 0; index < members->count; ++index )
      requeue_def_class_one(members->blocks[index]);

  if ( loop_definitions_worklist.head )
  {
    int requeued;
    do
    {
      SdsInvariantWorkItem *item = loop_definitions_worklist.head;
      clear_pair((unsigned int *)&loop_definitions_worklist);
      requeued = 0;
      while ( item )
      {
        SdsInvariantWorkItem *next = item->next;
        requeued |= queue_by_def_class(item);
        item = next;
      }
    }
    while ( requeued && loop_definitions_worklist.head );
  }

  if ( invariant_candidate_list.head )
  {
    int moved;
    do
    {
      moved = 0;
      SdsInvariantWorkItem *next;
      for ( SdsInvariantWorkItem *item = invariant_candidate_list.head;
            item; item = next )
      {
        next = item->next;
        if ( item->state == SDS_INVARIANT_CANDIDATE
          && (relation_covers(item->statement.owner_block)
           || (!expression_has_division_or_remainder(item_tree(&item->statement))
            && !live_at_exit((unsigned int *)item)))
          && is_only_def(&item->statement) )
          item->state = SDS_INVARIANT_SOLE_DEFINITION;

        if ( item->state == SDS_INVARIANT_SOLE_DEFINITION && uses_covered(&item->statement) )
        {
          moved = 1;
          item->state = SDS_INVARIANT_QUEUED;
          unlink_invariant_work(&invariant_candidate_list, item);
          append_invariant_work(&invariant_queue, item);
        }
      }
    }
    while ( moved && invariant_candidate_list.head );

    do
    {
      moved = 0;
      SdsInvariantWorkItem *next;
      for ( SdsInvariantWorkItem *item = invariant_candidate_list.head;
            item; item = next )
      {
        next = item->next;
        SdsExpression *tree = item_tree(&item->statement);
        if ( definition_set_bits > definition_count
          && (item->state == SDS_INVARIANT_CANDIDATE || item->state == SDS_INVARIANT_SOLE_DEFINITION)
          && !is_simple_address(tree->right_operand)
          && !expression_has_division_or_remainder(tree)
          && uses_covered(&item->statement) )
        {
          moved = 1;
          item->state = SDS_INVARIANT_QUEUED;
          unlink_invariant_work(&invariant_candidate_list, item);
          append_invariant_work(&temporary_invariant_queue, item);
        }
      }
    }
    while ( moved && invariant_candidate_list.head );
  }

  if ( !invariant_queue.head && !temporary_invariant_queue.head )
    return;
  SdsSourceFlowBlock *preheader = (SdsSourceFlowBlock *)add_preheader(invariant_analysis_first_block,
                                                                    current_invariant_loop);
  if ( !preheader )
    return;

  for ( SdsInvariantWorkItem *item = invariant_queue.head; item; item = item->next )
    move_invariant(preheader, &item->statement);
  for ( SdsInvariantWorkItem *item = temporary_invariant_queue.head;
        definition_set_bits > definition_count && item; item = item->next )
    move_invar_temp(preheader, &item->statement);

  lv_solve_loop(current_invariant_loop, preheader);
  rd_solve_loop(current_invariant_loop, preheader);
  if ( compiler_options.dump_function_passes )
    dump_blocks(invariant_analysis_first_block);
}
