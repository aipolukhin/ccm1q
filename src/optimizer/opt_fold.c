#include "compiler_abi.h"
#include "flow_labels.h"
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
int opt_fold(int *first_block, int fold_flags, int fold_pass)
{
  int successor_words;
  SdsExpression *test_effects_1;
  SdsExpression *test_effects_2;
  int successor_first_action;
  unsigned int *tail_last_link;
  int next_block;
  SdsSourceBranchTable *switch_table_b;
  SdsSwitchCaseChunk *case_chunk_b;
  SdsSourceBranchTable *switch_table_a;
  SdsSwitchCaseChunk *case_chunk_a;
  int successor_actions;
  unsigned int *block_last_link;
  SdsSourceBranchTable *switch_table_record;
  SdsSwitchCaseChunk *case_chunk_c;
  unsigned int lowest_line;
  unsigned int action_line;
  unsigned int highest_line;
  int *previous_block;
  int *block;
  unsigned char constant_truth[4];
  unsigned int case_index;
  int successor_view;
  int action;
  char changes;
  int target_block;
  int successor_block;
  int any_changes;

  if ( compiler_options.dump_flow_optimization )
  {
    lib_printf(str_starting_opt_fold, fold_flags, fold_pass);
    if ( !compiler_options.fold_branches )
      dump_blocks(first_block);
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
      dump_blocks(first_block);
    previous_block = 0;
    for ( block = first_block; block; block = (int *)*block )
    {
      SdsSourceFlowBlock *flow_block = (SdsSourceFlowBlock *)block;
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      if ( (fold_flags & 0x4001) == 0
        || !flow_block->branch_kind
        || !*block
        || (*((unsigned char *)block + 5) & 2) != 0
        && ((block[1] & 0x22) != 0 || block[2] && (block[2] != 1 || !block_ends_in_jump((int)block) || (int *)block[10] != block)) )
      {
        if ( (fold_flags & 2) != 0 && (block[1] & 0x20) == 0 && flow_block->branch_kind == SDS_BRANCH_FALL_THROUGH )
        {
          successor_block = *block;
          if ( successor_block )
          {
            if ( !((SdsSourceFlowBlock *)successor_block)->incoming_branches && (*(unsigned char *)(successor_block + 4) & 0x20) == 0 )
            {
              successor_view = successor_block;
              block[1] |= ((SdsSourceFlowBlock *)successor_block)->flags & 0xFFFFFFFD;
              *block = *(unsigned int *)successor_view;
              flow_block->branch_kind = ((SdsSourceFlowBlock *)successor_view)->branch_kind;
              block[10] = (int)((SdsSourceFlowBlock *)successor_view)->branch_target;
              successor_words = successor_view + 44;
              block[11] = *(unsigned int *)(successor_view + 44);
              block[12] = *(unsigned int *)(successor_words + 4);
              block[13] = *(unsigned int *)(successor_words + 8);
              block_last_link = *(unsigned int **)(block[5] + 4);
              if ( block_last_link )
              {
                successor_actions = *(unsigned int *)(successor_block + 16);
                *block_last_link = successor_actions;
                *(unsigned int *)(successor_actions + 4) = block_last_link;
              }
              else
              {
                block[4] = *(unsigned int *)(successor_block + 16);
              }
              block[5] = *(unsigned int *)(successor_block + 20);
              if ( fold_pass )
              {
                rebuild_block_items(block);
                find_block_objects((int)block);
              }
              ++changes;
            }
          }
        }
        if ( (fold_flags & 4) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( !((SdsSourceFlowBlock *)successor_block)->incoming_branches && is_empty_jump_block(successor_view) && falls_into((unsigned int *)successor_block, block[10]) )
            {
              target_block = block[10];
              block[12] = (int)make_logical_not((SdsExpression *)block[12]);
              block[10] = (int)((SdsSourceFlowBlock *)successor_block)->branch_target;
              move_labels(((SdsSourceFlowBlock *)successor_block)->branch_target, (SdsSourceFlowBlock *)successor_block, 0, 0);
              ((SdsSourceFlowBlock *)successor_block)->branch_kind = SDS_BRANCH_FALL_THROUGH;
              ((SdsSourceFlowBlock *)target_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              add_predecessors(target_block, -1);
              ++changes;
            }
          }
        }
        if ( (fold_flags & 8) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL || (fold_flags & 0x10) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(unsigned int *)successor_block;
            if ( target_block )
            {
              set_jump_target((int)block, merge_empty_chain(successor_block));
              ++changes;
            }
          }
        }
        if ( (fold_flags & 0x20) != 0 && flow_block->branch_kind == SDS_BRANCH_SWITCH )
        {
          switch_table_a = flow_block->case_table;
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(unsigned int *)successor_block;
            if ( target_block )
            {
              set_jump_target((int)block, merge_empty_chain(successor_block));
              ++changes;
            }
          }
          for ( case_chunk_a = switch_table_a->targets; case_chunk_a; case_chunk_a = case_chunk_a->next )
          {
            for ( case_index = 0; case_chunk_a->count > case_index; ++case_index )
            {
              successor_block = case_chunk_a->entries[case_index].target;
              if ( is_empty_fall_block(successor_block) )
              {
                target_block = *(unsigned int *)successor_block;
                if ( target_block )
                {
                  target_block = merge_empty_chain(successor_block);
                  case_chunk_a->entries[case_index].target = target_block;
                  add_predecessors(target_block, 1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x40) != 0 && block_ends_in_jump((int)block) && falls_into(block, block[10]) )
        {
          flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
          successor_block = block[10];
          ((SdsSourceFlowBlock *)successor_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          add_predecessors(successor_block, -1);
          ++changes;
        }
        if ( (fold_flags & 0x80u) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          if ( falls_into(block, block[10]) )
          {
            if ( !contains_conditional((SdsExpression *)block[12]) )
            {
              push_diagnostic_position(**(unsigned int **)(block[5] + 12));
              reset_expression_rewrite_state(block[12]);
              test_effects_1 = effects_of(block[12]);
              append_expression((int)block, (int)test_effects_1);
              pop_diagnostic_position();
              flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
              successor_block = block[10];
              ((SdsSourceFlowBlock *)successor_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              add_predecessors(successor_block, -1);
              ++changes;
              if ( fold_pass )
                find_block_objects((int)block);
            }
          }
        }
        if ( (fold_flags & 0x100) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL || (fold_flags & 0x200) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( (int *)successor_block != block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( (int)((SdsSourceFlowBlock *)successor_view)->branch_target != successor_block )
              {
                set_jump_target((int)block, merge_empty_chain(successor_block));
                ++changes;
              }
            }
          }
        }
        if ( (fold_flags & 0x400) != 0 && flow_block->branch_kind == SDS_BRANCH_SWITCH )
        {
          switch_table_b = flow_block->case_table;
          successor_block = block[10];
          if ( is_empty_jump_block(successor_block) )
          {
            target_block = (int)((SdsSourceFlowBlock *)successor_block)->branch_target;
            if ( target_block != successor_block )
            {
              set_jump_target((int)block, merge_empty_chain(successor_block));
              ++changes;
            }
          }
          for ( case_chunk_b = switch_table_b->targets; case_chunk_b; case_chunk_b = case_chunk_b->next )
          {
            for ( case_index = 0; case_chunk_b->count > case_index; ++case_index )
            {
              successor_block = case_chunk_b->entries[case_index].target;
              if ( is_empty_jump_block(successor_block) )
              {
                target_block = (int)((SdsSourceFlowBlock *)successor_block)->branch_target;
                if ( target_block != successor_block )
                {
                  target_block = merge_empty_chain(successor_block);
                  case_chunk_b->entries[case_index].target = target_block;
                  add_predecessors(target_block, 1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x800) != 0 )
        {
          if ( block_ends_in_jump((int)block) )
          {
            successor_block = *block;
            if ( successor_block )
            {
              successor_view = successor_block;
              if ( is_empty_jump_block(successor_block) )
              {
                if ( ((SdsSourceFlowBlock *)successor_view)->incoming_branches && (int)((SdsSourceFlowBlock *)successor_view)->branch_target == block[10] )
                {
                  flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                  ((SdsSourceFlowBlock *)successor_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                  add_predecessors((int)((SdsSourceFlowBlock *)successor_block)->branch_target, -1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x1000) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( (int)((SdsSourceFlowBlock *)successor_view)->branch_target == block[10] && !contains_conditional((SdsExpression *)block[12]) )
              {
                reset_expression_rewrite_state(block[12]);
                test_effects_2 = effects_of(block[12]);
                append_expression((int)block, (int)test_effects_2);
                pop_diagnostic_position();
                flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                ((SdsSourceFlowBlock *)successor_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                add_predecessors((int)((SdsSourceFlowBlock *)successor_block)->branch_target, -1);
                ++changes;
                if ( fold_pass )
                  find_block_objects((int)block);
              }
            }
          }
        }
        if ( (fold_flags & 0x8000) != 0 && flow_block->branch_kind == SDS_BRANCH_CONDITIONAL && constant_condition(block[12], constant_truth) )
        {
          if ( constant_truth[0] )
          {
            flow_block->branch_kind = SDS_BRANCH_JUMP;
            successor_block = *block;
            if ( successor_block )
              ((SdsSourceFlowBlock *)successor_block)->flags &= ~2u;
          }
          else
          {
            flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
            add_predecessors(block[10], -1);
          }
          ++changes;
          if ( fold_pass )
            find_block_objects((int)block);
          number_blocks(first_block);
        }
        if ( (fold_flags & 0x10000) != 0 && flow_block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
        {
          if ( constant_condition(block[12], constant_truth) )
          {
            successor_block = *block;
            if ( successor_block )
            {
              target_block = block[10];
              if ( target_block )
              {
                if ( block_is_empty(target_block) && ((SdsSourceFlowBlock *)target_block)->branch_kind == SDS_BRANCH_CONDITIONAL && (int)((SdsSourceFlowBlock *)target_block)->branch_target == successor_block )
                {
                  if ( constant_truth[0] )
                  {
                    flow_block->branch_kind = SDS_BRANCH_FALL_THROUGH;
                    add_predecessors(block[10], -1);
                    ((SdsSourceFlowBlock *)successor_block)->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
                    number_blocks(first_block);
                  }
                  else
                  {
                    flow_block->branch_kind = SDS_BRANCH_JUMP;
                    set_jump_target((int)block, *(unsigned int *)target_block);
                    add_predecessors(target_block, -1);
                  }
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x2000) != 0
          && first_block != block
          && (block[1] & 0x30) == 0
          && !block[2]
          && *block
          && (flow_block->branch_kind == SDS_BRANCH_FALL_THROUGH || !flow_block->branch_kind) )
        {
          next_block = *block;
          *previous_block = *block;
          ((SdsSourceFlowBlock *)next_block)->flags |= block[1] & 2;
          take_pending_flag2(block);
          tail_last_link = *(unsigned int **)(block[5] + 4);
          if ( tail_last_link )
          {
            successor_first_action = *(unsigned int *)(next_block + 16);
            *tail_last_link = successor_first_action;
            *(unsigned int *)(successor_first_action + 4) = tail_last_link;
            *(unsigned int *)(next_block + 16) = block[4];
          }
          ++changes;
          block = previous_block;
        }
        goto remember_previous_block;
      }
      if ( is_empty_jump_block((int)block) && (int *)block[10] != block )
      {
        move_labels(flow_block->branch_target, flow_block, 0, fold_flags & 1);
        goto redirect_branch_predecessors;
      }
      if ( block_is_empty((int)block) && flow_block->branch_kind == SDS_BRANCH_FALL_THROUGH )
        goto drop_empty_block_labels;
      lowest_line = -1;
      highest_line = 0;
      for ( action = block[4]; action; action = *(unsigned int *)action )
      {
        if ( *(unsigned char *)(action + 21) == 5 )
        {
          action_line = *(unsigned short *)(*(unsigned int *)(action + 24) + 18);
        }
        else if ( *(unsigned char *)(action + 21) == 9 )
        {
          action_line = *(unsigned int *)(action + 24);
        }
        else
        {
          if ( !*(unsigned int *)(action + 12) )
            continue;
          action_line = **(unsigned int **)(action + 12);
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
        if ( unreachable_last_line && (unreachable_last_line + 1 < lowest_line || unreachable_first_line - 1 > highest_line) )
        {
          warn_unreachable_code();
          unreachable_last_line = highest_line;
          unreachable_first_line = lowest_line;
        }
        if ( !unreachable_last_line || unreachable_first_line > lowest_line )
          unreachable_first_line = lowest_line;
        if ( !unreachable_last_line || unreachable_last_line < highest_line )
          unreachable_last_line = highest_line;
      }
      else if ( warning_enabled(compiler_options.discarded_code_warning_level, &unreachable_code_warning) )
      {
        report_warning_with_text(&unreachable_code_warning, (int)str_exact_line_unknown);
      }
drop_empty_block_labels:
      if ( (fold_flags & 1) != 0 )
        drop_label_actions(block);
redirect_branch_predecessors:
      if ( (fold_flags & 1) != 0 )
        bb_aire(block[10], (int)block);
      switch ( flow_block->branch_kind )
      {
        case SDS_BRANCH_NONE:
          ccm_template_error(str_fold_case_0_be_none);
          break;
        case SDS_BRANCH_FALL_THROUGH:
          successor_block = *block;
          if ( successor_block )
            ((SdsSourceFlowBlock *)successor_block)->flags &= ~2u;
          break;
        case SDS_BRANCH_JUMP:
        case SDS_BRANCH_RETURN_VALUE:
        case SDS_BRANCH_RETURN_MEMORY:
        case SDS_BRANCH_JUMP_WITH_CONDITION:
          add_predecessors(block[10], -1);
          break;
        case SDS_BRANCH_CONDITIONAL:
          successor_block = *block;
          add_predecessors(block[10], -1);
          if ( successor_block )
            ((SdsSourceFlowBlock *)successor_block)->flags &= ~2u;
          break;
        case SDS_BRANCH_SWITCH:
          add_predecessors(block[10], -1);
          switch_table_record = flow_block->case_table;
          for ( case_chunk_c = switch_table_record->targets; case_chunk_c; case_chunk_c = case_chunk_c->next )
          {
            for ( case_index = 0; case_chunk_c->count > case_index; ++case_index )
            {
              successor_block = case_chunk_c->entries[case_index].target;
              add_predecessors(successor_block, -1);
            }
          }
          add_label_action((unsigned int *)block, (unsigned int)switch_table_record->selector_symbol);
          switch_table_record->selector_symbol->saved_token_position = 0;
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
