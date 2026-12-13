#include "compiler_abi.h"
#include "flow_labels.h"
#include "branch_folding.h"
#include "options_file.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_starting_opt_fold[];
unsigned int dump_blocks(int *);
int poll_break(void);
extern int poll_break_counter;
int *rebuild_block_items(unsigned int *);
int find_block_objects(int);
SdsExpression *make_logical_not(SdsExpression *);
int add_predecessors(int, int);
int is_empty_jump_block(int);
int falls_into(unsigned int *, int);
int merge_empty_chain(int);
void set_jump_target(int, int);
int is_empty_fall_block(int);
int block_ends_in_jump(int);
int push_diagnostic_position(int);
void reset_expression_rewrite_state(int);
SdsExpression *effects_of(int);
SdsAction *append_expression(int, int);
int pop_diagnostic_position(void);
int contains_conditional(SdsExpression *);
unsigned int *number_blocks(unsigned int *);
int constant_condition(int, unsigned char *);
int block_is_empty(int);
int *take_pending_flag2(int *);
int warn_unreachable_code(void);
extern int unreachable_last_line;
extern int unreachable_first_line;
int report_warning_with_text(char *Format, int);
extern char unreachable_code_warning;
extern char str_exact_line_unknown[];
int warning_enabled(int, char *, ...);
unsigned int drop_label_actions(int *);
int bb_aire(int, int);
int ccm_template_error(char *Source);
extern char str_fold_case_0_be_none[];
SdsAction *add_label_action(unsigned int *, unsigned int);
int remove_code(int, int);
extern char str_changes[];
extern char str_ending_opt_fold[];
int opt_fold(SdsSourceFlowBlock *first_block, unsigned int fold_flags, int fold_pass)
{
  SdsExpression *test_effects_1;
  SdsExpression *test_effects_2;
  SdsAction *successor_first_action;
  SdsAction *last_moved_action;
  SdsSourceFlowBlock *next_block;
  SdsSourceBranchTable *switch_table_b;
  SdsSwitchCaseChunk *case_chunk_b;
  SdsSourceBranchTable *switch_table_a;
  SdsSwitchCaseChunk *case_chunk_a;
  SdsAction *last_retained_action;
  SdsSourceBranchTable *switch_table_record;
  SdsSwitchCaseChunk *case_chunk_c;
  unsigned int lowest_line;
  unsigned int action_line;
  unsigned int highest_line;
  SdsSourceFlowBlock *previous_block;
  SdsSourceFlowBlock *block;
  unsigned char constant_truth[4];
  unsigned int case_index;
  SdsAction *action;
  char changes;
  SdsSourceFlowBlock *target_block;
  SdsSourceFlowBlock *successor_block;
  int any_changes;

  if ( compiler_options.dump_flow_optimization )
  {
    lib_printf(str_starting_opt_fold, fold_flags, fold_pass);
    if ( !compiler_options.fold_branches )
      dump_blocks((int *)first_block);
  }
  any_changes = 0;
  if ( !compiler_options.fold_branches )
    return any_changes;
  changes = 0;
  do
  {
    any_changes |= changes;
    changes = 0;
    if ( compiler_options.dump_flow_optimization )
      dump_blocks((int *)first_block);
    previous_block = 0;
    for ( block = first_block; block; block = block->next )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      if ( (fold_flags & (BRANCH_FOLD_UNREACHABLE_LABELS | BRANCH_FOLD_UNREACHABLE_BLOCKS)) == 0
        || !block->branch_kind
        || !block->next
        || ((block->flags & SDS_BLOCK_REACHABLE)
          && ((block->flags & (SDS_BLOCK_NO_FALL_THROUGH_ENTRY | SDS_BLOCK_PRESERVE_ENTRY))
            || (block->incoming_branches
              && (block->incoming_branches != 1 || !block_ends_in_jump((int)block) || block->branch_target != block)))) )
      {
        if ( (fold_flags & BRANCH_FOLD_JOIN_FALLTHROUGH) != 0 && (block->flags & SDS_BLOCK_PRESERVE_ENTRY) == 0 && block->branch_kind == SDS_BRANCH_FALL_THROUGH )
        {
          successor_block = block->next;
          if ( successor_block )
          {
            if ( !successor_block->incoming_branches && (successor_block->flags & SDS_BLOCK_PRESERVE_ENTRY) == 0 )
            {
              block->flags |= successor_block->flags & ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              block->next = successor_block->next;
              block->branch_kind = successor_block->branch_kind;
              block->branch_target = successor_block->branch_target;
              block->deferred_branch_labels = successor_block->deferred_branch_labels;
              block->branch_expression = successor_block->branch_expression;
              block->case_table = successor_block->case_table;
              last_retained_action = block->last_action->previous;
              if ( last_retained_action )
              {
                last_retained_action->next = successor_block->first_action;
                successor_block->first_action->previous = last_retained_action;
              }
              else
              {
                block->first_action = successor_block->first_action;
              }
              block->last_action = successor_block->last_action;
              if ( fold_pass )
              {
                rebuild_block_items((unsigned int *)block);
                find_block_objects((int)block);
              }
              ++changes;
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_INVERT_OVER_JUMP) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          successor_block = block->next;
          if ( successor_block )
          {
            if ( !successor_block->incoming_branches && is_empty_jump_block((int)successor_block) && falls_into((unsigned int *)successor_block, (int)block->branch_target) )
            {
              target_block = block->branch_target;
              block->branch_expression = make_logical_not(block->branch_expression);
              block->branch_target = successor_block->branch_target;
              move_labels(successor_block->branch_target, successor_block, 0, 0);
              successor_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
              target_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              add_predecessors((int)target_block, -1);
              ++changes;
            }
          }
        }
        if ( ((fold_flags & BRANCH_FOLD_CONDITIONAL_TO_EMPTY_FALLTHROUGH) && block->branch_kind == SDS_BRANCH_CONDITIONAL)
          || ((fold_flags & BRANCH_FOLD_JUMP_TO_EMPTY_FALLTHROUGH) && block_ends_in_jump((int)block)) )
        {
          successor_block = block->branch_target;
          if ( is_empty_fall_block((int)successor_block) )
          {
            target_block = successor_block->next;
            if ( target_block )
            {
              set_jump_target((int)block, merge_empty_chain((int)successor_block));
              ++changes;
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_SWITCH_TO_EMPTY_FALLTHROUGH) != 0 && block->branch_kind == SDS_BRANCH_SWITCH )
        {
          switch_table_a = block->case_table;
          successor_block = block->branch_target;
          if ( is_empty_fall_block((int)successor_block) )
          {
            target_block = successor_block->next;
            if ( target_block )
            {
              set_jump_target((int)block, merge_empty_chain((int)successor_block));
              ++changes;
            }
          }
          for ( case_chunk_a = switch_table_a->targets; case_chunk_a; case_chunk_a = case_chunk_a->next )
          {
            for ( case_index = 0; case_chunk_a->count > case_index; ++case_index )
            {
              successor_block = case_chunk_a->entries[case_index].target_block;
              if ( is_empty_fall_block((int)successor_block) )
              {
                target_block = successor_block->next;
                if ( target_block )
                {
                  target_block = (SdsSourceFlowBlock *)merge_empty_chain((int)successor_block);
                  case_chunk_a->entries[case_index].target_block = target_block;
                  add_predecessors((int)target_block, 1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_ADJACENT_JUMP) != 0 && block_ends_in_jump((int)block) && falls_into((unsigned int *)block, (int)block->branch_target) )
        {
          block->branch_kind = SDS_BRANCH_FALL_THROUGH;
          successor_block = block->branch_target;
          successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          add_predecessors((int)successor_block, -1);
          ++changes;
        }
        if ( (fold_flags & BRANCH_FOLD_ADJACENT_CONDITIONAL) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          if ( falls_into((unsigned int *)block, (int)block->branch_target) )
          {
            if ( !contains_conditional(block->branch_expression) )
            {
              push_diagnostic_position(block->last_action->source_statement->diagnostic_position);
              reset_expression_rewrite_state((int)block->branch_expression);
              test_effects_1 = effects_of((int)block->branch_expression);
              append_expression((int)block, (int)test_effects_1);
              pop_diagnostic_position();
              block->branch_kind = SDS_BRANCH_FALL_THROUGH;
              successor_block = block->branch_target;
              successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              add_predecessors((int)successor_block, -1);
              ++changes;
              if ( fold_pass )
                find_block_objects((int)block);
            }
          }
        }
        if ( ((fold_flags & BRANCH_FOLD_CONDITIONAL_THROUGH_EMPTY_JUMP) && block->branch_kind == SDS_BRANCH_CONDITIONAL)
          || ((fold_flags & BRANCH_FOLD_JUMP_THROUGH_EMPTY_JUMP) && block_ends_in_jump((int)block)) )
        {
          successor_block = block->branch_target;
          if ( successor_block != block )
          {
            if ( is_empty_jump_block((int)successor_block) )
            {
              if ( successor_block->branch_target != successor_block )
              {
                set_jump_target((int)block, merge_empty_chain((int)successor_block));
                ++changes;
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_SWITCH_THROUGH_EMPTY_JUMP) != 0 && block->branch_kind == SDS_BRANCH_SWITCH )
        {
          switch_table_b = block->case_table;
          successor_block = block->branch_target;
          if ( is_empty_jump_block((int)successor_block) )
          {
            target_block = successor_block->branch_target;
            if ( target_block != successor_block )
            {
              set_jump_target((int)block, merge_empty_chain((int)successor_block));
              ++changes;
            }
          }
          for ( case_chunk_b = switch_table_b->targets; case_chunk_b; case_chunk_b = case_chunk_b->next )
          {
            for ( case_index = 0; case_chunk_b->count > case_index; ++case_index )
            {
              successor_block = case_chunk_b->entries[case_index].target_block;
              if ( is_empty_jump_block((int)successor_block) )
              {
                target_block = successor_block->branch_target;
                if ( target_block != successor_block )
                {
                  target_block = (SdsSourceFlowBlock *)merge_empty_chain((int)successor_block);
                  case_chunk_b->entries[case_index].target_block = target_block;
                  add_predecessors((int)target_block, 1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_DUPLICATE_ADJACENT_JUMP) != 0 )
        {
          if ( block_ends_in_jump((int)block) )
          {
            successor_block = block->next;
            if ( successor_block )
            {
              if ( is_empty_jump_block((int)successor_block) )
              {
                if ( successor_block->incoming_branches && successor_block->branch_target == block->branch_target )
                {
                  block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                  successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                  add_predecessors((int)successor_block->branch_target, -1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_CONDITIONAL_AND_ADJACENT_JUMP) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          successor_block = block->next;
          if ( successor_block )
          {
            if ( is_empty_jump_block((int)successor_block) )
            {
              if ( successor_block->branch_target == block->branch_target && !contains_conditional(block->branch_expression) )
              {
                reset_expression_rewrite_state((int)block->branch_expression);
                test_effects_2 = effects_of((int)block->branch_expression);
                append_expression((int)block, (int)test_effects_2);
                pop_diagnostic_position();
                block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                add_predecessors((int)successor_block->branch_target, -1);
                ++changes;
                if ( fold_pass )
                  find_block_objects((int)block);
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_CONSTANT_CONDITIONAL) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL && constant_condition((int)block->branch_expression, constant_truth) )
        {
          if ( constant_truth[0] )
          {
            block->branch_kind = SDS_BRANCH_JUMP;
            successor_block = block->next;
            if ( successor_block )
              successor_block->flags &= ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          }
          else
          {
            block->branch_kind = SDS_BRANCH_FALL_THROUGH;
            add_predecessors((int)block->branch_target, -1);
          }
          ++changes;
          if ( fold_pass )
            find_block_objects((int)block);
          number_blocks((unsigned int *)first_block);
        }
        if ( (fold_flags & BRANCH_FOLD_CONSTANT_JUMP_WITH_CONDITION) != 0 && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
        {
          if ( constant_condition((int)block->branch_expression, constant_truth) )
          {
            successor_block = block->next;
            if ( successor_block )
            {
              target_block = block->branch_target;
              if ( target_block )
              {
                if ( block_is_empty((int)target_block) && target_block->branch_kind == SDS_BRANCH_CONDITIONAL && target_block->branch_target == successor_block )
                {
                  if ( constant_truth[0] )
                  {
                    block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                    add_predecessors((int)block->branch_target, -1);
                    successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                    number_blocks((unsigned int *)first_block);
                  }
                  else
                  {
                    block->branch_kind = SDS_BRANCH_JUMP;
                    set_jump_target((int)block, (int)target_block->next);
                    add_predecessors((int)target_block, -1);
                  }
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & BRANCH_FOLD_REMOVE_EMPTY_BLOCKS) != 0
          && first_block != block
          && (block->flags & (SDS_BLOCK_HAS_CODE | SDS_BLOCK_PRESERVE_ENTRY)) == 0
          && !block->incoming_branches
          && block->next
          && (block->branch_kind == SDS_BRANCH_FALL_THROUGH || !block->branch_kind) )
        {
          next_block = block->next;
          previous_block->next = block->next;
          next_block->flags |= block->flags & SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          take_pending_flag2((int *)block);
          last_moved_action = block->last_action->previous;
          if ( last_moved_action )
          {
            successor_first_action = next_block->first_action;
            last_moved_action->next = successor_first_action;
            successor_first_action->previous = last_moved_action;
            next_block->first_action = block->first_action;
          }
          ++changes;
          block = previous_block;
        }
        goto remember_previous_block;
      }
      if ( is_empty_jump_block((int)block) && block->branch_target != block )
      {
        move_labels(block->branch_target, block, 0, fold_flags & 1);
        goto redirect_branch_predecessors;
      }
      if ( block_is_empty((int)block) && block->branch_kind == SDS_BRANCH_FALL_THROUGH )
        goto drop_empty_block_labels;
      lowest_line = -1;
      highest_line = 0;
      for ( action = block->first_action; action; action = action->next )
      {
        if ( action->kind == SDS_ACTION_SOURCE_LABEL )
        {
          action_line = action->source_label->label_source_position;
        }
        else if ( action->kind == SDS_ACTION_LISTING_LINES )
        {
          action_line = action->payload;
        }
        else
        {
          if ( !action->source_statement )
            continue;
          action_line = action->source_statement->diagnostic_position;
        }
        if ( action_line )
        {
          if ( action_line < lowest_line )
            lowest_line = action_line;
          if ( action_line > highest_line )
            highest_line = action_line;
        }
      }
      if ( highest_line )
      {
        if ( unreachable_last_line && ((unsigned int)(unreachable_last_line + 1) < lowest_line || (unsigned int)(unreachable_first_line - 1) > highest_line) )
        {
          warn_unreachable_code();
          unreachable_last_line = highest_line;
          unreachable_first_line = lowest_line;
        }
        if ( !unreachable_last_line || (unsigned int)unreachable_first_line > lowest_line )
          unreachable_first_line = lowest_line;
        if ( !unreachable_last_line || (unsigned int)unreachable_last_line < highest_line )
          unreachable_last_line = highest_line;
      }
      else if ( warning_enabled(compiler_options.discarded_code_warning_level, &unreachable_code_warning) )
      {
        report_warning_with_text(&unreachable_code_warning, (int)str_exact_line_unknown);
      }
drop_empty_block_labels:
      if ( (fold_flags & BRANCH_FOLD_UNREACHABLE_LABELS) != 0 )
        drop_label_actions((int *)block);
redirect_branch_predecessors:
      if ( (fold_flags & BRANCH_FOLD_UNREACHABLE_LABELS) != 0 )
        bb_aire((int)block->branch_target, (int)block);
      switch ( block->branch_kind )
      {
        case SDS_BRANCH_NONE:
          ccm_template_error(str_fold_case_0_be_none);
          break;
        case SDS_BRANCH_FALL_THROUGH:
          successor_block = block->next;
          if ( successor_block )
            successor_block->flags &= ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          break;
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_RETURN_VALUE:
        case SDS_BRANCH_RETURN_MEMORY:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          add_predecessors((int)block->branch_target, -1);
          break;
        case SDS_BRANCH_CONDITIONAL:
          successor_block = block->next;
          add_predecessors((int)block->branch_target, -1);
          if ( successor_block )
            successor_block->flags &= ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          break;
        case SDS_BRANCH_SWITCH:
          add_predecessors((int)block->branch_target, -1);
          switch_table_record = block->case_table;
          for ( case_chunk_c = switch_table_record->targets; case_chunk_c; case_chunk_c = case_chunk_c->next )
          {
            for ( case_index = 0; case_chunk_c->count > case_index; ++case_index )
            {
              successor_block = case_chunk_c->entries[case_index].target_block;
              add_predecessors((int)successor_block, -1);
            }
          }
          add_label_action((unsigned int *)block, (unsigned int)switch_table_record->selector_symbol);
          switch_table_record->selector_symbol->label_source_position = 0;
          break;
        default:
          break;
      }
      remove_code((int)block, 0);
      ++changes;
remember_previous_block:
      previous_block = block;
    }
    if ( compiler_options.dump_flow_optimization )
      lib_printf(str_changes, changes);
  }
  while ( changes );
  if ( compiler_options.dump_flow_optimization )
    lib_printf(str_ending_opt_fold);
  return any_changes;
}
