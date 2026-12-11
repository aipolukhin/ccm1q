/* 00441ae0 opt_fold (BINARY_TAG: prints "starting opt_fold", "changes = %d", "ending opt_fold" under opt_5b: fold_branches' rule passes by a mask of rules) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_starting_opt_fold[] __asm__("s_==============_starting_opt_fold_004a68d8");
extern _DWORD __cdecl dump_blocks(int *) __asm__("FUN_004720d0");
extern char opt_27 __asm__("DAT_004be667");
extern char opt_38 __asm__("DAT_004be678");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int *__cdecl rebuild_block_items(_DWORD *) __asm__("FUN_0040af9b");
extern int __cdecl find_block_objects(int) __asm__("FUN_0046339c");
extern SdsNodeCandidate *__cdecl make_logical_not(SdsNodeCandidate *) __asm__("FUN_0048b62d");
extern void __cdecl move_labels(int, int, int, int) __asm__("FUN_0040a65b");
extern int __cdecl add_predecessors(int, int) __asm__("FUN_00407b19");
extern BOOL __cdecl is_empty_jump_block(int) __asm__("FUN_0040a386");
extern BOOL __cdecl falls_into(_DWORD *, int) __asm__("FUN_0040a454");
extern int __cdecl merge_empty_chain(int) __asm__("FUN_00442d64");
extern void __cdecl set_jump_target(int, int) __asm__("FUN_00409767");
extern BOOL __cdecl is_empty_fall_block(int) __asm__("FUN_0040a40a");
extern BOOL __cdecl block_ends_in_jump(int) __asm__("FUN_0040a31f");
extern int __cdecl push_diagnostic_position(int) __asm__("FUN_0041ba4c");
extern void __cdecl clear_tree_flag_80(int) __asm__("FUN_00472b4a");
extern SdsNodeCandidate *__cdecl effects_of(int) __asm__("FUN_0040b97b");
extern SdsCompilerActionCandidate *__cdecl append_expression(int, int) __asm__("FUN_00407dff");
extern int pop_diagnostic_position() __asm__("FUN_0041baf2");
extern int __cdecl contains_conditional(SdsNodeCandidate *) __asm__("FUN_00420dfa");
extern _DWORD *__cdecl number_blocks(_DWORD *) __asm__("FUN_00442fba");
extern int __cdecl constant_condition(int, _BYTE *) __asm__("FUN_00421e60");
extern BOOL __cdecl block_is_empty(int) __asm__("FUN_0040a35d");
extern int *__cdecl take_pending_flag2(int *) __asm__("FUN_00442cfd");
extern int warn_unreachable_code(void) __asm__("FUN_00441a1d");
extern int unreachable_last_line __asm__("DAT_004b85dc");
extern int unreachable_first_line __asm__("DAT_004b85d8");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char unreachable_code_warning __asm__("DAT_004a68a0");
extern char str_exact_line_unknown[] __asm__("s_,_exact_line_unknown_004a6918");
extern BOOL warning_enabled(int, char *, ...) __asm__("FUN_0045584f");
extern char opt_68 __asm__("DAT_004be6a8");
extern _DWORD __cdecl drop_label_actions(int *) __asm__("FUN_0040a964");
extern BOOL __cdecl bb_aire(int, int) __asm__("FUN_0040a5d3");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fold_case_0_be_none[] __asm__("s_fold:_case_0_-_be_none_004a6930");
extern SdsCompilerActionCandidate *__cdecl add_label_action(_DWORD *, unsigned int) __asm__("FUN_00408411");
extern int __cdecl remove_code(int, int) __asm__("FUN_0040a83e");
extern char str_changes[] __asm__("s_changes_=_%d_004a6948");
extern char str_ending_opt_fold[] __asm__("s_===============_ending_opt_fold_=_004a6958");
int __cdecl opt_fold(int *first_block, int fold_flags, int fold_pass) __asm__("FUN_00441ae0");

int __cdecl opt_fold(int *first_block, int fold_flags, int fold_pass)
{
  int successor_words; // eax
  int merged_target_1; // eax
  int merged_target_2; // eax
  SdsNodeCandidate *test_effects_1; // eax
  int merged_target_3; // eax
  int merged_target_4; // eax
  SdsNodeCandidate *test_effects_2; // eax
  int successor_first_action; // [esp+4Ch] [ebp-74h]
  _DWORD *tail_last_link; // [esp+50h] [ebp-70h]
  int next_block; // [esp+54h] [ebp-6Ch]
  int switch_table_b; // [esp+58h] [ebp-68h]
  _DWORD *case_chunk_b; // [esp+60h] [ebp-60h]
  int switch_table_a; // [esp+64h] [ebp-5Ch]
  _DWORD *case_chunk_a; // [esp+6Ch] [ebp-54h]
  int successor_actions; // [esp+70h] [ebp-50h]
  _DWORD *block_last_link; // [esp+74h] [ebp-4Ch]
  unsigned int *switch_table_record; // [esp+78h] [ebp-48h]
  _DWORD *case_chunk_c; // [esp+80h] [ebp-40h]
  unsigned int lowest_line; // [esp+84h] [ebp-3Ch]
  unsigned int action_line; // [esp+88h] [ebp-38h]
  unsigned int highest_line; // [esp+8Ch] [ebp-34h]
  int *previous_block; // [esp+90h] [ebp-30h]
  int *block; // [esp+9Ch] [ebp-24h]
  _BYTE constant_truth[4]; // [esp+A0h] [ebp-20h] BYREF
  unsigned int case_index; // [esp+A4h] [ebp-1Ch]
  int successor_view; // [esp+A8h] [ebp-18h]
  int action; // [esp+ACh] [ebp-14h]
  char changes; // [esp+B0h] [ebp-10h]
  int target_block; // [esp+B4h] [ebp-Ch]
  int successor_block; // [esp+B8h] [ebp-8h]
  int any_changes; // [esp+BCh] [ebp-4h]

  if ( opt_38 )
  {
    lib_printf(str_starting_opt_fold, fold_flags, fold_pass);
    if ( !opt_27 )
      dump_blocks(first_block);
  }
  any_changes = 0;
  if ( !opt_27 )
    return any_changes;
  changes = 0;
  do
  {
    any_changes |= changes;
    changes = 0;
    if ( opt_38 )
      dump_blocks(first_block);
    previous_block = nullptr;
    for ( block = first_block; block; block = (int *)*block )
    {
      if ( (unsigned int)++poll_break_counter >= 0x32 )
        poll_break();
      if ( (fold_flags & 0x4001) == 0
        || !*((_BYTE *)block + 36)
        || !*block
        || (*((_BYTE *)block + 5) & 2) != 0
        && ((block[1] & 0x22) != 0 || block[2] && (block[2] != 1 || !block_ends_in_jump((int)block) || (int *)block[10] != block)) )
      {
        if ( (fold_flags & 2) != 0 && (block[1] & 0x20) == 0 && *((_BYTE *)block + 36) == 1 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            if ( !*(_DWORD *)(successor_block + 8) && (*(_BYTE *)(successor_block + 4) & 0x20) == 0 )
            {
              successor_view = successor_block;
              block[1] |= *(_DWORD *)(successor_block + 4) & 0xFFFFFFFD;
              *block = *(_DWORD *)successor_view;
              *((_BYTE *)block + 36) = *(_BYTE *)(successor_view + 36);
              block[10] = *(_DWORD *)(successor_view + 40);
              successor_words = successor_view + 44;
              block[11] = *(_DWORD *)(successor_view + 44);
              block[12] = *(_DWORD *)(successor_words + 4);
              block[13] = *(_DWORD *)(successor_words + 8);
              block_last_link = *(_DWORD **)(block[5] + 4);
              if ( block_last_link )
              {
                successor_actions = *(_DWORD *)(successor_block + 16);
                *block_last_link = successor_actions;
                *(_DWORD *)(successor_actions + 4) = block_last_link;
              }
              else
              {
                block[4] = *(_DWORD *)(successor_block + 16);
              }
              block[5] = *(_DWORD *)(successor_block + 20);
              if ( fold_pass )
              {
                rebuild_block_items(block);
                find_block_objects((int)block);
              }
              ++changes;
            }
          }
        }
        if ( (fold_flags & 4) != 0 && *((_BYTE *)block + 36) == 3 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( !*(_DWORD *)(successor_block + 8) && is_empty_jump_block(successor_view) && falls_into((_DWORD *)successor_block, block[10]) )
            {
              target_block = block[10];
              block[12] = (int)make_logical_not((SdsNodeCandidate *)block[12]);
              block[10] = *(_DWORD *)(successor_block + 40);
              move_labels(*(_DWORD *)(successor_block + 40), successor_block, 0, 0);
              *(_BYTE *)(successor_block + 36) = 1;
              *(_DWORD *)(target_block + 4) |= 2u;
              add_predecessors(target_block, -1);
              ++changes;
            }
          }
        }
        if ( (fold_flags & 8) != 0 && *((_BYTE *)block + 36) == 3 || (fold_flags & 0x10) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(_DWORD *)successor_block;
            if ( target_block )
            {
              merged_target_1 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_1);
              ++changes;
            }
          }
        }
        if ( (fold_flags & 0x20) != 0 && *((_BYTE *)block + 36) == 5 )
        {
          switch_table_a = block[13];
          successor_block = block[10];
          if ( is_empty_fall_block(successor_block) )
          {
            target_block = *(_DWORD *)successor_block;
            if ( target_block )
            {
              merged_target_2 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_2);
              ++changes;
            }
          }
          for ( case_chunk_a = *(_DWORD **)(switch_table_a + 4); case_chunk_a; case_chunk_a = (_DWORD *)*case_chunk_a )
          {
            for ( case_index = 0; case_chunk_a[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_a[2 * case_index + 3];
              if ( is_empty_fall_block(successor_block) )
              {
                target_block = *(_DWORD *)successor_block;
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
          *((_BYTE *)block + 36) = 1;
          successor_block = block[10];
          *(_DWORD *)(successor_block + 4) |= 2u;
          add_predecessors(successor_block, -1);
          ++changes;
        }
        if ( (fold_flags & 0x80u) != 0 && *((_BYTE *)block + 36) == 3 )
        {
          if ( falls_into(block, block[10]) )
          {
            if ( !contains_conditional((SdsNodeCandidate *)block[12]) )
            {
              push_diagnostic_position(**(_DWORD **)(block[5] + 12));
              clear_tree_flag_80(block[12]);
              test_effects_1 = effects_of(block[12]);
              append_expression((int)block, (int)test_effects_1);
              pop_diagnostic_position();
              *((_BYTE *)block + 36) = 1;
              successor_block = block[10];
              *(_DWORD *)(successor_block + 4) |= 2u;
              add_predecessors(successor_block, -1);
              ++changes;
              if ( fold_pass )
                find_block_objects((int)block);
            }
          }
        }
        if ( (fold_flags & 0x100) != 0 && *((_BYTE *)block + 36) == 3 || (fold_flags & 0x200) != 0 && block_ends_in_jump((int)block) )
        {
          successor_block = block[10];
          if ( (int *)successor_block != block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( *(_DWORD *)(successor_view + 40) != successor_block )
              {
                merged_target_3 = merge_empty_chain(successor_block);
                set_jump_target((int)block, merged_target_3);
                ++changes;
              }
            }
          }
        }
        if ( (fold_flags & 0x400) != 0 && *((_BYTE *)block + 36) == 5 )
        {
          switch_table_b = block[13];
          successor_block = block[10];
          if ( is_empty_jump_block(successor_block) )
          {
            target_block = *(_DWORD *)(successor_block + 40);
            if ( target_block != successor_block )
            {
              merged_target_4 = merge_empty_chain(successor_block);
              set_jump_target((int)block, merged_target_4);
              ++changes;
            }
          }
          for ( case_chunk_b = *(_DWORD **)(switch_table_b + 4); case_chunk_b; case_chunk_b = (_DWORD *)*case_chunk_b )
          {
            for ( case_index = 0; case_chunk_b[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_b[2 * case_index + 3];
              if ( is_empty_jump_block(successor_block) )
              {
                target_block = *(_DWORD *)(successor_block + 40);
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
                if ( *(_DWORD *)(successor_view + 8) && *(_DWORD *)(successor_view + 40) == block[10] )
                {
                  *((_BYTE *)block + 36) = 1;
                  *(_DWORD *)(successor_block + 4) |= 2u;
                  add_predecessors(*(_DWORD *)(successor_block + 40), -1);
                  ++changes;
                }
              }
            }
          }
        }
        if ( (fold_flags & 0x1000) != 0 && *((_BYTE *)block + 36) == 3 )
        {
          successor_block = *block;
          if ( successor_block )
          {
            successor_view = successor_block;
            if ( is_empty_jump_block(successor_block) )
            {
              if ( *(_DWORD *)(successor_view + 40) == block[10] && !contains_conditional((SdsNodeCandidate *)block[12]) )
              {
                clear_tree_flag_80(block[12]);
                test_effects_2 = effects_of(block[12]);
                append_expression((int)block, (int)test_effects_2);
                pop_diagnostic_position();
                *((_BYTE *)block + 36) = 1;
                *(_DWORD *)(successor_block + 4) |= 2u;
                add_predecessors(*(_DWORD *)(successor_block + 40), -1);
                ++changes;
                if ( fold_pass )
                  find_block_objects((int)block);
              }
            }
          }
        }
        if ( (fold_flags & 0x8000) != 0 && *((_BYTE *)block + 36) == 3 && constant_condition(block[12], constant_truth) )
        {
          if ( constant_truth[0] )
          {
            *((_BYTE *)block + 36) = 2;
            successor_block = *block;
            if ( successor_block )
              *(_DWORD *)(successor_block + 4) &= ~2u;
          }
          else
          {
            *((_BYTE *)block + 36) = 1;
            add_predecessors(block[10], -1);
          }
          ++changes;
          if ( fold_pass )
            find_block_objects((int)block);
          number_blocks(first_block);
        }
        if ( (fold_flags & 0x10000) != 0 && *((_BYTE *)block + 36) == 7 )
        {
          if ( constant_condition(block[12], constant_truth) )
          {
            successor_block = *block;
            if ( successor_block )
            {
              target_block = block[10];
              if ( target_block )
              {
                if ( block_is_empty(target_block) && *(_BYTE *)(target_block + 36) == 3 && *(_DWORD *)(target_block + 40) == successor_block )
                {
                  if ( constant_truth[0] )
                  {
                    *((_BYTE *)block + 36) = 1;
                    add_predecessors(block[10], -1);
                    *(_DWORD *)(successor_block + 4) |= 2u;
                    number_blocks(first_block);
                  }
                  else
                  {
                    *((_BYTE *)block + 36) = 2;
                    set_jump_target((int)block, *(_DWORD *)target_block);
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
          && (*((_BYTE *)block + 36) == 1 || !*((_BYTE *)block + 36)) )
        {
          next_block = *block;
          *previous_block = *block;
          *(_DWORD *)(next_block + 4) |= block[1] & 2;
          take_pending_flag2(block);
          tail_last_link = *(_DWORD **)(block[5] + 4);
          if ( tail_last_link )
          {
            successor_first_action = *(_DWORD *)(next_block + 16);
            *tail_last_link = successor_first_action;
            *(_DWORD *)(successor_first_action + 4) = tail_last_link;
            *(_DWORD *)(next_block + 16) = block[4];
          }
          ++changes;
          block = previous_block;
        }
        goto LABEL_10;
      }
      if ( is_empty_jump_block((int)block) && (int *)block[10] != block )
      {
        move_labels(block[10], (int)block, 0, fold_flags & 1);
        goto LABEL_60;
      }
      if ( block_is_empty((int)block) && *((_BYTE *)block + 36) == 1 )
        goto LABEL_58;
      lowest_line = -1;
      highest_line = 0;
      for ( action = block[4]; action; action = *(_DWORD *)action )
      {
        if ( *(_BYTE *)(action + 21) == 5 )
        {
          action_line = *(unsigned __int16 *)(*(_DWORD *)(action + 24) + 18);
        }
        else if ( *(_BYTE *)(action + 21) == 9 )
        {
          action_line = *(_DWORD *)(action + 24);
        }
        else
        {
          if ( !*(_DWORD *)(action + 12) )
            continue;
          action_line = **(_DWORD **)(action + 12);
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
      else if ( warning_enabled(opt_68, &unreachable_code_warning) )
      {
        report_warning_with_text(&unreachable_code_warning, (int)str_exact_line_unknown);
      }
LABEL_58:
      if ( (fold_flags & 1) != 0 )
        drop_label_actions(block);
LABEL_60:
      if ( (fold_flags & 1) != 0 )
        bb_aire(block[10], (int)block);
      switch ( *((_BYTE *)block + 36) )
      {
        case 0:
          ccm_template_error(str_fold_case_0_be_none);
          break;
        case 1:
          successor_block = *block;
          if ( successor_block )
            *(_DWORD *)(successor_block + 4) &= ~2u;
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
            *(_DWORD *)(successor_block + 4) &= ~2u;
          break;
        case 5:
          add_predecessors(block[10], -1);
          switch_table_record = (unsigned int *)block[13];
          for ( case_chunk_c = (_DWORD *)switch_table_record[1]; case_chunk_c; case_chunk_c = (_DWORD *)*case_chunk_c )
          {
            for ( case_index = 0; case_chunk_c[1] > case_index; ++case_index )
            {
              successor_block = case_chunk_c[2 * case_index + 3];
              add_predecessors(successor_block, -1);
            }
          }
          add_label_action(block, *switch_table_record);
          *(_WORD *)(*switch_table_record + 18) = 0;
          break;
        default:
          break;
      }
      remove_code((int)block, 0);
      ++changes;
LABEL_10:
      previous_block = block;
    }
    if ( opt_38 )
      lib_printf(str_changes, changes);
  }
  while ( changes );
  if ( opt_38 )
    lib_printf(str_ending_opt_fold);
  return any_changes;
}
