#include "compiler_abi.h"
#include "flow_lists.h"
#include "options_file.h"

int report_warning_with_text(char *format, int);
extern char loop_resource_limit_warning[];
extern SdsSymbol *current_function_symbol;
extern unsigned int block_set_bits;
extern int block_ordinal_count;
extern unsigned int definition_set_bits;
extern unsigned int definition_count;
unsigned int *clear_pair(unsigned int *);
extern SdsFlowList invariant_candidate_list;
extern SdsFlowList loop_definitions_worklist;
extern SdsFlowList invariant_queue;
extern SdsFlowList temporary_invariant_queue;
extern SdsLoopRecord *current_invariant_loop;
int is_only_def(int);
int relation_covers(SdsSourceFlowBlock *first);
int item_tree(int);
int expression_has_division_or_remainder(SdsExpression *);
int live_at_exit(unsigned int *);
int unlink_block_list(unsigned int *, int);
int append_block_list(unsigned int *, int);
int uses_covered(int);
int is_simple_address(int);
int add_preheader(SdsSourceFlowBlock *, SdsLoopRecord *);
extern SdsSourceFlowBlock *invariant_analysis_first_block;
int move_invariant(unsigned int *, unsigned int *);
int move_invar_temp(unsigned int *, unsigned int *);
int lv_solve_loop(int, int);
int rd_solve_loop(int, int);
unsigned int dump_blocks(int);

void loop_invariants(SdsLoopRecord *loop)
{
  if ( block_set_bits <= (unsigned int)block_ordinal_count || definition_set_bits <= definition_count )
  {
    report_warning_with_text(loop_resource_limit_warning, (int)current_function_symbol->name);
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
      SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)loop_definitions_worklist.head;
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
      for ( SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)invariant_candidate_list.head;
            item; item = next )
      {
        next = item->next;
        if ( item->state == SDS_INVARIANT_CANDIDATE
          && (relation_covers(item->statement.owner_block)
           || (!expression_has_division_or_remainder((SdsExpression *)item_tree((int)item))
            && !live_at_exit((unsigned int *)item)))
          && is_only_def((int)item) )
          item->state = SDS_INVARIANT_SOLE_DEFINITION;

        if ( item->state == SDS_INVARIANT_SOLE_DEFINITION && uses_covered((int)item) )
        {
          moved = 1;
          item->state = SDS_INVARIANT_QUEUED;
          unlink_block_list((unsigned int *)&invariant_candidate_list, (int)item);
          append_block_list((unsigned int *)&invariant_queue, (int)item);
        }
      }
    }
    while ( moved && invariant_candidate_list.head );

    do
    {
      moved = 0;
      SdsInvariantWorkItem *next;
      for ( SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)invariant_candidate_list.head;
            item; item = next )
      {
        next = item->next;
        SdsExpression *tree = (SdsExpression *)item_tree((int)item);
        if ( definition_set_bits > definition_count
          && (item->state == SDS_INVARIANT_CANDIDATE || item->state == SDS_INVARIANT_SOLE_DEFINITION)
          && !is_simple_address(tree->high_word_or_right)
          && !expression_has_division_or_remainder(tree)
          && uses_covered((int)item) )
        {
          moved = 1;
          item->state = SDS_INVARIANT_QUEUED;
          unlink_block_list((unsigned int *)&invariant_candidate_list, (int)item);
          append_block_list((unsigned int *)&temporary_invariant_queue, (int)item);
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

  for ( SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)invariant_queue.head; item; item = item->next )
    move_invariant((unsigned int *)preheader, (unsigned int *)item);
  for ( SdsInvariantWorkItem *item = (SdsInvariantWorkItem *)temporary_invariant_queue.head;
        definition_set_bits > definition_count && item; item = item->next )
    move_invar_temp((unsigned int *)preheader, (unsigned int *)item);

  lv_solve_loop((int)current_invariant_loop, (int)preheader);
  rd_solve_loop((int)current_invariant_loop, (int)preheader);
  if ( compiler_options.dump_function_passes )
    dump_blocks((int)invariant_analysis_first_block);
}
