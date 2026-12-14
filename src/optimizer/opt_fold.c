#include "compiler_abi.h"
#include "flow_blocks.h"
#include "driver_diagnostics.h"
#include "expression_operands.h"
#include "object_uses.h"
#include "flow_labels.h"
#include "branch_folding.h"
#include "options_file.h"
#include "ir_action_codes.h"

int lib_printf(const char *const Format, ...);
extern char str_starting_opt_fold[];
int poll_break(void);
extern int poll_break_counter;
void set_jump_target(int, int);
int push_diagnostic_position(int);
SdsAction *append_expression(int, int);
int pop_diagnostic_position(void);
int contains_conditional(SdsExpression *);
extern int unreachable_last_line;
extern int unreachable_first_line;
extern char unreachable_code_warning;
extern char str_exact_line_unknown[];
extern char str_fold_case_0_be_none[];
SdsAction *add_label_action(unsigned int *, unsigned int);
extern char str_changes[];
extern char str_ending_opt_fold[];
static int can_discard_block(const SdsSourceFlowBlock *block, unsigned int fold_flags)
{
  if (!(fold_flags & (BRANCH_FOLD_UNREACHABLE_LABELS | BRANCH_FOLD_UNREACHABLE_BLOCKS)) ||
      !block->branch_kind || !block->next)
    return 0;
  if (!(block->flags & SDS_BLOCK_REACHABLE))
    return 1;
  if (block->flags & (SDS_BLOCK_NO_FALL_THROUGH_ENTRY | SDS_BLOCK_PRESERVE_ENTRY))
    return 0;
  return !block->incoming_branches ||
         (block->incoming_branches == 1 && block_ends_in_jump(block) && block->branch_target == block);
}

/* Retain the successor's exit and splice its actions over the old block tail. */
static int join_fallthrough_block(SdsSourceFlowBlock *block, int repair_objects)
{
  SdsSourceFlowBlock *successor;
  SdsAction *last_action;

  if ((block->flags & SDS_BLOCK_PRESERVE_ENTRY) || block->branch_kind != SDS_BRANCH_FALL_THROUGH)
    return 0;
  successor = block->next;
  if (!successor || successor->incoming_branches || (successor->flags & SDS_BLOCK_PRESERVE_ENTRY))
    return 0;

  block->flags |= successor->flags & ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
  block->next = successor->next;
  block->branch_kind = successor->branch_kind;
  block->branch_target = successor->branch_target;
  block->deferred_branch_labels = successor->deferred_branch_labels;
  block->branch_expression = successor->branch_expression;
  block->case_table = successor->case_table;

  last_action = block->last_action->previous;
  if (last_action) {
    last_action->next = successor->first_action;
    successor->first_action->previous = last_action;
  } else {
    block->first_action = successor->first_action;
  }
  block->last_action = successor->last_action;
  if (repair_objects) {
    rebuild_block_items(block);
    find_block_objects(block);
  }
  return 1;
}

static int invert_branch_over_jump(SdsSourceFlowBlock *block)
{
  SdsSourceFlowBlock *successor = block->next;
  SdsSourceFlowBlock *target = block->branch_target;

  if (!successor || successor->incoming_branches || !is_empty_jump_block(successor) ||
      !falls_into(successor, target))
    return 0;

  block->branch_expression = make_logical_not(block->branch_expression);
  block->branch_target = successor->branch_target;
  move_labels(successor->branch_target, successor, 0, 0);
  successor->branch_kind = SDS_BRANCH_FALL_THROUGH;
  target->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
  adjust_incoming_branch_count(target, -1);
  return 1;
}

static int can_skip_case_target(const SdsSourceFlowBlock *target, int through_jump)
{
  if (through_jump)
    return is_empty_jump_block(target) && target->branch_target != target;
  return is_empty_fall_block(target) && target->next;
}

/* The default and each case have independent incoming branch counts. */
static unsigned int redirect_empty_switch_targets(SdsSourceFlowBlock *block, int through_jump)
{
  SdsSourceBranchTable *cases = block->case_table;
  SdsSourceFlowBlock *target = block->branch_target;
  SdsSwitchCaseChunk *chunk;
  unsigned int index;
  unsigned int changes = 0;

  if (can_skip_case_target(target, through_jump)) {
    set_jump_target((int)block, (int)merge_empty_chain(target));
    ++changes;
  }
  for (chunk = cases->targets; chunk; chunk = chunk->next) {
    for (index = 0; index < chunk->count; ++index) {
      target = chunk->entries[index].target_block;
      if (can_skip_case_target(target, through_jump)) {
        target = merge_empty_chain(target);
        chunk->entries[index].target_block = target;
        adjust_incoming_branch_count(target, 1);
        ++changes;
      }
    }
  }
  return changes;
}

static void preserve_branch_effects(SdsSourceFlowBlock *block)
{
  reset_expression_rewrite_state(block->branch_expression);
  append_expression((int)block, (int)effects_of(block->branch_expression));
}

static int fold_block_branches(SdsSourceFlowBlock *first_block, SdsSourceFlowBlock *block,
                               unsigned int fold_flags, int fold_pass)
{
  SdsSourceFlowBlock *target_block;
  SdsSourceFlowBlock *successor_block;
  unsigned char constant_truth;
  int changes = 0;

  if (fold_flags & BRANCH_FOLD_JOIN_FALLTHROUGH)
    changes += join_fallthrough_block(block, fold_pass);

  if ((fold_flags & BRANCH_FOLD_INVERT_OVER_JUMP) && block->branch_kind == SDS_BRANCH_CONDITIONAL)
    changes += invert_branch_over_jump(block);

  if ( ((fold_flags & BRANCH_FOLD_CONDITIONAL_TO_EMPTY_FALLTHROUGH) && block->branch_kind == SDS_BRANCH_CONDITIONAL)
    || ((fold_flags & BRANCH_FOLD_JUMP_TO_EMPTY_FALLTHROUGH) && block_ends_in_jump(block)) )
  {
    successor_block = block->branch_target;
    if ( is_empty_fall_block(successor_block) )
    {
      target_block = successor_block->next;
      if ( target_block )
      {
        set_jump_target((int)block, (int)merge_empty_chain(successor_block));
        ++changes;
      }
    }
  }
  if ((fold_flags & BRANCH_FOLD_SWITCH_TO_EMPTY_FALLTHROUGH) && block->branch_kind == SDS_BRANCH_SWITCH)
    changes += redirect_empty_switch_targets(block, 0);

  if ( (fold_flags & BRANCH_FOLD_ADJACENT_JUMP) != 0 && block_ends_in_jump(block) && falls_into(block, block->branch_target) )
  {
    block->branch_kind = SDS_BRANCH_FALL_THROUGH;
    successor_block = block->branch_target;
    successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
    adjust_incoming_branch_count(successor_block, -1);
    ++changes;
  }
  if ( (fold_flags & BRANCH_FOLD_ADJACENT_CONDITIONAL) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL )
  {
    if ( falls_into(block, block->branch_target) )
    {
      if ( !contains_conditional(block->branch_expression) )
      {
        push_diagnostic_position(block->last_action->source_statement->diagnostic_position);
        preserve_branch_effects(block);
        pop_diagnostic_position();
        block->branch_kind = SDS_BRANCH_FALL_THROUGH;
        successor_block = block->branch_target;
        successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
        adjust_incoming_branch_count(successor_block, -1);
        ++changes;
        if ( fold_pass )
          find_block_objects(block);
      }
    }
  }
  if ( ((fold_flags & BRANCH_FOLD_CONDITIONAL_THROUGH_EMPTY_JUMP) && block->branch_kind == SDS_BRANCH_CONDITIONAL)
    || ((fold_flags & BRANCH_FOLD_JUMP_THROUGH_EMPTY_JUMP) && block_ends_in_jump(block)) )
  {
    successor_block = block->branch_target;
    if ( successor_block != block )
    {
      if ( is_empty_jump_block(successor_block) )
      {
        if ( successor_block->branch_target != successor_block )
        {
          set_jump_target((int)block, (int)merge_empty_chain(successor_block));
          ++changes;
        }
      }
    }
  }
  if ((fold_flags & BRANCH_FOLD_SWITCH_THROUGH_EMPTY_JUMP) && block->branch_kind == SDS_BRANCH_SWITCH)
    changes += redirect_empty_switch_targets(block, 1);

  if ( (fold_flags & BRANCH_FOLD_DUPLICATE_ADJACENT_JUMP) != 0 )
  {
    if ( block_ends_in_jump(block) )
    {
      successor_block = block->next;
      if ( successor_block )
      {
        if ( is_empty_jump_block(successor_block) )
        {
          if ( successor_block->incoming_branches && successor_block->branch_target == block->branch_target )
          {
            block->branch_kind = SDS_BRANCH_FALL_THROUGH;
            successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
            adjust_incoming_branch_count(successor_block->branch_target, -1);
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
      if ( is_empty_jump_block(successor_block) )
      {
        if ( successor_block->branch_target == block->branch_target && !contains_conditional(block->branch_expression) )
        {
          preserve_branch_effects(block);
          pop_diagnostic_position();
          block->branch_kind = SDS_BRANCH_FALL_THROUGH;
          successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
          adjust_incoming_branch_count(successor_block->branch_target, -1);
          ++changes;
          if ( fold_pass )
            find_block_objects(block);
        }
      }
    }
  }
  if ( (fold_flags & BRANCH_FOLD_CONSTANT_CONDITIONAL) != 0 && block->branch_kind == SDS_BRANCH_CONDITIONAL && constant_condition(block->branch_expression, &constant_truth) )
  {
    if ( constant_truth )
    {
      block->branch_kind = SDS_BRANCH_JUMP;
      successor_block = block->next;
      if ( successor_block )
        successor_block->flags &= ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
    }
    else
    {
      block->branch_kind = SDS_BRANCH_FALL_THROUGH;
      adjust_incoming_branch_count(block->branch_target, -1);
    }
    ++changes;
    if ( fold_pass )
      find_block_objects(block);
    number_blocks(first_block);
  }
  if ( (fold_flags & BRANCH_FOLD_CONSTANT_JUMP_WITH_CONDITION) != 0 && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
  {
    if ( constant_condition(block->branch_expression, &constant_truth) )
    {
      successor_block = block->next;
      if ( successor_block )
      {
        target_block = block->branch_target;
        if ( target_block )
        {
          if ( block_is_empty(target_block) && target_block->branch_kind == SDS_BRANCH_CONDITIONAL && target_block->branch_target == successor_block )
          {
            if ( constant_truth )
            {
              block->branch_kind = SDS_BRANCH_FALL_THROUGH;
              adjust_incoming_branch_count(block->branch_target, -1);
              successor_block->flags |= SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
              number_blocks(first_block);
            }
            else
            {
              block->branch_kind = SDS_BRANCH_JUMP;
              set_jump_target((int)block, (int)target_block->next);
              adjust_incoming_branch_count(target_block, -1);
            }
            ++changes;
          }
        }
      }
    }
  }
  return changes;
}

static void note_discarded_block(SdsSourceFlowBlock *block)
{
  unsigned int lowest_line;
  unsigned int highest_line;
  unsigned int action_line;
  const SdsAction *action;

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
    report_warning_with_text(&unreachable_code_warning, str_exact_line_unknown);
  }
}

static void discard_unreachable_block(SdsSourceFlowBlock *block, unsigned int fold_flags)
{
  SdsSourceFlowBlock *successor_block;
  SdsSourceBranchTable *switch_table_record;
  const SdsSwitchCaseChunk *case_chunk;
  unsigned int case_index;

  if (is_empty_jump_block(block) && block->branch_target != block) {
    move_labels(block->branch_target, block, 0, fold_flags & BRANCH_FOLD_UNREACHABLE_LABELS);
  } else {
    if (!block_is_empty(block) || block->branch_kind != SDS_BRANCH_FALL_THROUGH)
      note_discarded_block(block);
    if (fold_flags & BRANCH_FOLD_UNREACHABLE_LABELS)
      drop_label_actions(block);
  }
  if ( (fold_flags & BRANCH_FOLD_UNREACHABLE_LABELS) != 0 )
    move_deferred_branch_labels(block->branch_target, block);
  switch ( block->branch_kind )
  {
    case SDS_BRANCH_NONE:
      report_internal_error(str_fold_case_0_be_none);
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
      adjust_incoming_branch_count(block->branch_target, -1);
      break;
    case SDS_BRANCH_CONDITIONAL:
      successor_block = block->next;
      adjust_incoming_branch_count(block->branch_target, -1);
      if ( successor_block )
        successor_block->flags &= ~SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
      break;
    case SDS_BRANCH_SWITCH:
      adjust_incoming_branch_count(block->branch_target, -1);
      switch_table_record = block->case_table;
      for ( case_chunk = switch_table_record->targets; case_chunk; case_chunk = case_chunk->next )
      {
        for ( case_index = 0; case_chunk->count > case_index; ++case_index )
        {
          successor_block = case_chunk->entries[case_index].target_block;
          adjust_incoming_branch_count(successor_block, -1);
        }
      }
      add_label_action((unsigned int *)block, (unsigned int)switch_table_record->selector_symbol);
      switch_table_record->selector_symbol->label_source_position = 0;
      break;
    default:
      break;
  }
  remove_code(block, 0);
}

static int remove_empty_fallthrough(SdsSourceFlowBlock *first_block, SdsSourceFlowBlock *previous_block,
                                    SdsSourceFlowBlock *block, unsigned int fold_flags)
{
  SdsSourceFlowBlock *next_block;
  SdsAction *last_moved_action;
  SdsAction *successor_first_action;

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
    clear_folded_exit_action(block);
    last_moved_action = block->last_action->previous;
    if ( last_moved_action )
    {
      successor_first_action = next_block->first_action;
      last_moved_action->next = successor_first_action;
      successor_first_action->previous = last_moved_action;
      next_block->first_action = block->first_action;
    }
    return 1;
  }
  return 0;
}

int opt_fold(SdsSourceFlowBlock *first_block, unsigned int fold_flags, int fold_pass)
{
  SdsSourceFlowBlock *previous_block;
  SdsSourceFlowBlock *block;
  char changes;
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
    for ( block = first_block; block; block = block->next )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      if (can_discard_block(block, fold_flags)) {
        discard_unreachable_block(block, fold_flags);
        ++changes;
      } else {
        changes += fold_block_branches(first_block, block, fold_flags, fold_pass);
        if (remove_empty_fallthrough(first_block, previous_block, block, fold_flags)) {
          ++changes;
          block = previous_block;
        }
      }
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
