#include "compiler_abi.h"
#include "flow_blocks.h"
#include "options_file.h"
#include "branch_folding.h"
#include "ir_action_codes.h"
#include "symbol_kinds.h"

unsigned int number_blocks(unsigned int *);
extern int unreachable_last_line;
extern int unreachable_first_line;
int bb_aire(int, int);
unsigned int no_code_after(int *);
int block_ends_in_jump(int);
int warn_unreachable_code(void);
unsigned int *rebuild_items(unsigned int *);
int fold_branches(unsigned int *first_block, int fold_mode, int tail_pass)
{
  SdsAction *next_action;
  SdsAction *previous_action;
  SdsAction *label_action;
  SdsSourceFlowBlock *jump_block;
  int tail_changed;
  SdsSourceFlowBlock *jump_target;
  int any_changes;
  int tail_fold_changes;
  int jump_fold_changes;
  SdsSourceFlowBlock *entry = (SdsSourceFlowBlock *)first_block;
  const unsigned int redirect_flags = BRANCH_FOLD_JOIN_FALLTHROUGH
    | BRANCH_FOLD_JUMP_TO_EMPTY_FALLTHROUGH | BRANCH_FOLD_SWITCH_TO_EMPTY_FALLTHROUGH
    | BRANCH_FOLD_JUMP_THROUGH_EMPTY_JUMP | BRANCH_FOLD_SWITCH_THROUGH_EMPTY_JUMP;
  const unsigned int final_flags = BRANCH_FOLD_JOIN_FALLTHROUGH | BRANCH_FOLD_INVERT_OVER_JUMP
    | BRANCH_FOLD_CONDITIONAL_TO_EMPTY_FALLTHROUGH | BRANCH_FOLD_ADJACENT_JUMP
    | BRANCH_FOLD_ADJACENT_CONDITIONAL | BRANCH_FOLD_CONDITIONAL_THROUGH_EMPTY_JUMP
    | BRANCH_FOLD_DUPLICATE_ADJACENT_JUMP | BRANCH_FOLD_CONDITIONAL_AND_ADJACENT_JUMP
    | BRANCH_FOLD_REMOVE_EMPTY_BLOCKS | BRANCH_FOLD_CONSTANT_CONDITIONAL
    | BRANCH_FOLD_CONSTANT_JUMP_WITH_CONDITION;

  any_changes = 0;
  do
  {
    tail_changed = 0;
    number_blocks(first_block);
    unreachable_last_line = 0;
    unreachable_first_line = 0;
    if ( !fold_mode )
    {
      unsigned int initial_flags = compiler_options.extended_branch_folding
        ? BRANCH_FOLD_UNREACHABLE_LABELS | BRANCH_FOLD_REMOVE_EMPTY_BLOCKS : 0;
      any_changes |= opt_fold(entry, initial_flags, 0);
    }
    tail_fold_changes = opt_fold(entry, BRANCH_FOLD_CONDITIONAL_AND_ADJACENT_JUMP, fold_mode) | any_changes;
    jump_fold_changes = opt_fold(entry, redirect_flags, fold_mode) | tail_fold_changes;
    if ( !fold_mode )
    {
      for ( jump_block = entry; jump_block; jump_block = jump_block->next )
      {
        if ( block_ends_in_jump((int)jump_block) )
        {
          jump_target = jump_block->branch_target;
          bb_aire((int)jump_target, (int)jump_block);
          if ( jump_block != jump_target )
          {
merge_jump_block_actions:
            previous_action = 0;
            for ( label_action = jump_block->first_action; label_action; label_action = label_action->next )
            {
              if ( label_action->kind == SDS_ACTION_SOURCE_LABEL
                && label_action->source_label->record_class == SDS_SYMBOL_USER_LABEL
                && no_code_after((int *)label_action) )
              {
                next_action = label_action->next;
                if ( previous_action )
                  previous_action->next = next_action;
                else
                  jump_block->first_action = next_action;
                if ( next_action )
                  next_action->previous = previous_action;
                else
                  jump_block->last_action = previous_action;
                label_action->next = jump_target->first_action;
                label_action->previous = 0;
                if ( jump_target->first_action )
                  jump_target->first_action->previous = label_action;
                else
                  jump_target->last_action = label_action;
                jump_target->first_action = label_action;
                goto merge_jump_block_actions;
              }
              previous_action = label_action;
            }
          }
        }
      }
    }
    unsigned int unreachable = compiler_options.extended_branch_folding ? BRANCH_FOLD_UNREACHABLE_BLOCKS : 0;
    any_changes = opt_fold(entry, final_flags | unreachable, fold_mode) | jump_fold_changes;
    if ( unreachable_last_line )
      warn_unreachable_code();
    if ( tail_pass && opt_tail((SdsSourceFlowBlock *)first_block) )
    {
      any_changes |= 1u;
      tail_changed = 1;
      fold_mode |= 1u;
    }
  }
  while ( tail_changed );
  rebuild_items(first_block);
  return any_changes;
}
