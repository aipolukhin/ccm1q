#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_starting_opt_fold[];
extern unsigned int __cdecl dump_blocks(int *);
extern int poll_break();
extern int poll_break_counter;
extern int *__cdecl rebuild_block_items(unsigned int *);
extern int __cdecl find_block_objects(int);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern void __cdecl move_labels(int, int, int, int);
extern int __cdecl add_predecessors(int, int);
extern int __cdecl is_empty_jump_block(int);
extern int __cdecl falls_into(unsigned int *, int);
extern int __cdecl merge_empty_chain(int);
extern void __cdecl set_jump_target(int, int);
extern int __cdecl is_empty_fall_block(int);
extern int __cdecl block_ends_in_jump(int);
extern int __cdecl push_diagnostic_position(int);
extern void __cdecl reset_expression_rewrite_state(int);
extern SdsExpression *__cdecl effects_of(int);
extern SdsAction *__cdecl append_expression(int, int);
extern int pop_diagnostic_position();
extern int __cdecl contains_conditional(SdsExpression *);
extern unsigned int *__cdecl number_blocks(unsigned int *);
extern int __cdecl constant_condition(int, unsigned char *);
extern int __cdecl block_is_empty(int);
extern int *__cdecl take_pending_flag2(int *);
extern int warn_unreachable_code(void);
extern int unreachable_last_line;
extern int unreachable_first_line;
extern int __cdecl report_warning_with_text(char *Format, int);
extern char unreachable_code_warning;
extern char str_exact_line_unknown[];
extern int warning_enabled(int, char *, ...);
extern unsigned int __cdecl drop_label_actions(int *);
extern int __cdecl bb_aire(int, int);
extern int __cdecl ccm_template_error(char *Source);
extern char str_fold_case_0_be_none[];
extern SdsAction *__cdecl add_label_action(unsigned int *, unsigned int);
extern int __cdecl remove_code(int, int);
extern char str_changes[];
extern char str_ending_opt_fold[];
int __cdecl opt_fold(int *first_block, int fold_flags, int fold_pass);

int __cdecl opt_fold(int *first_block, int fold_flags, int fold_pass)
{
  int successor_words;
  int merged_target_1;
  int merged_target_2;
  SdsExpression *test_effects_1;
  int merged_target_3;
  int merged_target_4;
  SdsExpression *test_effects_2;
  int successor_first_action;
  unsigned int *tail_last_link;
  int next_block;
  int switch_table_b;
  unsigned int *case_chunk_b;
  int switch_table_a;
  unsigned int *case_chunk_a;
  int successor_actions;
  unsigned int *block_last_link;
  unsigned int *switch_table_record;
  unsigned int *case_chunk_c;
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
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      if ( (fold_flags & 0x4001) == 0
        || !*((unsigned char *)block + 36)
        || !*block
        || (*((unsigned char *)block + 5) & 2) != 0
        && ((block[1] & 0x22) != 0 || block[2] && (block[2] != 1 || !block_ends_in_jump((int)block) || (int *)block[10] != block)) )
      {
        if ( (fold_flags & 2) != 0 && (block[1] & 0x20) == 0 && *((unsigned char *)block + 36) == 1 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            if ( !*(unsigned int *)(successor_block + 8) && (*(unsigned char *)(successor_block + 4) & 0x20) == 0 )
            {
              successor_view = successor_block;
              block[1] |= *(unsigned int *)(successor_block + 4) & 0xFFFFFFFD;
              *block = *(unsigned int *)successor_view;
              *((unsigned char *)block + 36) = *(unsigned char *)(successor_view + 36);
              block[10] = *(unsigned int *)(successor_view + 40);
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
        if ( (fold_flags & 4) != 0 && *((unsigned char *)block + 36) == 3 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( !*(unsigned int *)(successor_block + 8) && is_empty_jump_block(successor_view) && falls_into((unsigned int *)successor_block, block[10]) )
            {
              target_block = block[10];
              block[12] = (int)make_logical_not((SdsExpression *)block[12]);
              block[10] = *(unsigned int *)(successor_block + 40);
              move_labels(*(unsigned int *)(successor_block + 40), successor_block, 0, 0);
              *(unsigned char *)(successor_block + 36) = 1;
              *(unsigned int *)(target_block + 4) |= 2u;
              add_predecessors(target_block, -1);
              ++changes;
            }
          }
        }
        if ( (fold_flags & 8) != 0 && *((unsigned char *)block + 36) == 3 || (fold_flags & 0x10) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(unsigned int *)successor_block;
            if ( target_block )
            {
              merged_target_1 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_1);
              ++changes;
            }
          }
        }
        if ( (fold_flags & 0x20) != 0 && *((unsigned char *)block + 36) == 5 )
        {
          switch_table_a = block[13];
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(unsigned int *)successor_block;
            if ( target_block )
            {
              merged_target_2 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_2);
              ++changes;
            }
          }
          for ( case_chunk_a = *(unsigned int **)(switch_table_a + 4); case_chunk_a; case_chunk_a = (unsigned int *)*case_chunk_a )
          {
            for ( case_index = 0; case_chunk_a[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_a[2 * case_index + 3];
              if ( is_empty_fall_block(successor_block) )
              {
                target_block = *(unsigned int *)successor_block;
                if ( target_block )
                {
                  target_block = merge_empty_chain(successor_block);
                  case_chunk_a[2 * case_index + 3] = target_block;
                  add_predecessors(target_block, 1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x40) != 0 && block_ends_in_jump((int)block) && falls_into(block, block[10]) )
        {
          *((unsigned char *)block + 36) = 1;
          successor_block = block[10];
          *(unsigned int *)(successor_block + 4) |= 2u;
          add_predecessors(successor_block, -1);
          ++changes;
        }
        if ( (fold_flags & 0x80u) != 0 && *((unsigned char *)block + 36) == 3 )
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
              *((unsigned char *)block + 36) = 1;
              successor_block = block[10];
              *(unsigned int *)(successor_block + 4) |= 2u;
              add_predecessors(successor_block, -1);
              ++changes;
              if ( fold_pass )
                find_block_objects((int)block);
            }
          }
        }
        if ( (fold_flags & 0x100) != 0 && *((unsigned char *)block + 36) == 3 || (fold_flags & 0x200) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( (int *)successor_block != block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( *(unsigned int *)(successor_view + 40) != successor_block )
              {
                merged_target_3 = merge_empty_chain(successor_block);
                set_jump_target((int)block, merged_target_3);
                ++changes;
              }
            }
          }
        }
        if ( (fold_flags & 0x400) != 0 && *((unsigned char *)block + 36) == 5 )
        {
          switch_table_b = block[13];
          successor_block = block[10];
          if ( is_empty_jump_block(successor_block) )
          {
            target_block = *(unsigned int *)(successor_block + 40);
            if ( target_block != successor_block )
            {
              merged_target_4 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_4);
              ++changes;
            }
          }
          for ( case_chunk_b = *(unsigned int **)(switch_table_b + 4); case_chunk_b; case_chunk_b = (unsigned int *)*case_chunk_b )
          {
            for ( case_index = 0; case_chunk_b[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_b[2 * case_index + 3];
              if ( is_empty_jump_block(successor_block) )
              {
                target_block = *(unsigned int *)(successor_block + 40);
                if ( target_block != successor_block )
                {
                  target_block = merge_empty_chain(successor_block);
                  case_chunk_b[2 * case_index + 3] = target_block;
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
                if ( *(unsigned int *)(successor_view + 8) && *(unsigned int *)(successor_view + 40) == block[10] )
                {
                  *((unsigned char *)block + 36) = 1;
                  *(unsigned int *)(successor_block + 4) |= 2u;
                  add_predecessors(*(unsigned int *)(successor_block + 40), -1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x1000) != 0 && *((unsigned char *)block + 36) == 3 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( *(unsigned int *)(successor_view + 40) == block[10] && !contains_conditional((SdsExpression *)block[12]) )
              {
                reset_expression_rewrite_state(block[12]);
                test_effects_2 = effects_of(block[12]);
                append_expression((int)block, (int)test_effects_2);
                pop_diagnostic_position();
                *((unsigned char *)block + 36) = 1;
                *(unsigned int *)(successor_block + 4) |= 2u;
                add_predecessors(*(unsigned int *)(successor_block + 40), -1);
                ++changes;
                if ( fold_pass )
                  find_block_objects((int)block);
              }
            }
          }
        }
        if ( (fold_flags & 0x8000) != 0 && *((unsigned char *)block + 36) == 3 && constant_condition(block[12], constant_truth) )
        {
          if ( constant_truth[0] )
          {
            *((unsigned char *)block + 36) = 2;
            successor_block = *block;
            if ( successor_block )
              *(unsigned int *)(successor_block + 4) &= ~2u;
          }
          else
          {
            *((unsigned char *)block + 36) = 1;
            add_predecessors(block[10], -1);
          }
          ++changes;
          if ( fold_pass )
            find_block_objects((int)block);
          number_blocks(first_block);
        }
        if ( (fold_flags & 0x10000) != 0 && *((unsigned char *)block + 36) == 7 )
        {
          if ( constant_condition(block[12], constant_truth) )
          {
            successor_block = *block;
            if ( successor_block )
            {
              target_block = block[10];
              if ( target_block )
              {
                if ( block_is_empty(target_block) && *(unsigned char *)(target_block + 36) == 3 && *(unsigned int *)(target_block + 40) == successor_block )
                {
                  if ( constant_truth[0] )
                  {
                    *((unsigned char *)block + 36) = 1;
                    add_predecessors(block[10], -1);
                    *(unsigned int *)(successor_block + 4) |= 2u;
                    number_blocks(first_block);
                  }
                  else
                  {
                    *((unsigned char *)block + 36) = 2;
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
          && (*((unsigned char *)block + 36) == 1 || !*((unsigned char *)block + 36)) )
        {
          next_block = *block;
          *previous_block = *block;
          *(unsigned int *)(next_block + 4) |= block[1] & 2;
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
        move_labels(block[10], (int)block, 0, fold_flags & 1);
        goto redirect_branch_predecessors;
      }
      if ( block_is_empty((int)block) && *((unsigned char *)block + 36) == 1 )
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
      switch ( *((unsigned char *)block + 36) )
      {
        case 0:
          ccm_template_error(str_fold_case_0_be_none);
          break;
        case 1:
          successor_block = *block;
          if ( successor_block )
            *(unsigned int *)(successor_block + 4) &= ~2u;
          break;
        case 2:
        case 4:
        case 6:
        case 7:
          add_predecessors(block[10], -1);
          break;
        case 3:
          successor_block = *block;
          add_predecessors(block[10], -1);
          if ( successor_block )
            *(unsigned int *)(successor_block + 4) &= ~2u;
          break;
        case 5:
          add_predecessors(block[10], -1);
          switch_table_record = (unsigned int *)block[13];
          for ( case_chunk_c = (unsigned int *)switch_table_record[1]; case_chunk_c; case_chunk_c = (unsigned int *)*case_chunk_c )
          {
            for ( case_index = 0; case_chunk_c[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_c[2 * case_index + 3];
              add_predecessors(successor_block, -1);
            }
          }
          add_label_action(block, *switch_table_record);
          *(unsigned short *)(*switch_table_record + 18) = 0;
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
