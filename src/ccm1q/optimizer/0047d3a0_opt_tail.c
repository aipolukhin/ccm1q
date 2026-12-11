/* 0047d3a0 opt_tail (BINARY_PREFIX: strings opt_tail - ...) */
#include "ccm1q_raw.h"
extern char opt_2e __asm__("DAT_004be66e");
extern _DWORD *__cdecl find_block_predecessors(_DWORD *first_block) __asm__("FUN_0046a215");
extern int poll_break() __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int *__cdecl pool_alloc_12(int *pool_mark) __asm__("FUN_00429eb7");
extern int tail_match_groups __asm__("DAT_004b9ccc");
extern int tail_match_svstk __asm__("DAT_004b9cd0");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_opt_tail_finding_matches[] __asm__("s_opt_tail:_finding_matches:_004ae678");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004ae694[] __asm__("DAT_004ae694");
extern int __cdecl lib_fflush(FILE *Stream) __asm__("_fflush");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern void *__cdecl find_extent(void *, int, int) __asm__("FUN_0047ddb4");
extern int __cdecl record_tail_match(_DWORD *) __asm__("FUN_0047dba1");
extern char str_opt_tail_pre_merging[] __asm__("s_opt_tail:_pre-merging_004ae698");
extern int tail_merged_flag __asm__("DAT_004bc818");
extern int __cdecl split_tail(int, int) __asm__("FUN_0047d9bd");
extern char str_opt_tail_new_branch_point[] __asm__("s_opt_tail:_new_branch_point(%ld):_004ae6b0");
extern char str_empty_004ae6d4[] __asm__("s_-->_004ae6d4");
extern char ccm1q_ref_004ae6dc[] __asm__("DAT_004ae6dc");
extern char ccm1q_ref_004ae6e0[] __asm__("DAT_004ae6e0");
extern int __cdecl redirect_tail(int, int, int) __asm__("FUN_0047dae9");
extern char str_opt_tail_using_new_branch_point[] __asm__("s_opt_tail:_using_new_branch_point_004ae6e4");
extern char ccm1q_ref_004ae70c[] __asm__("DAT_004ae70c");
extern char str_empty_004ae710[] __asm__("s_-->_004ae710");
extern char ccm1q_ref_004ae718[] __asm__("DAT_004ae718");
extern char str_opt_tail_post_merging_changes[] __asm__("s_opt_tail:_post-merging,_changes_=_004ae71c");
extern _DWORD __cdecl dump_blocks(_DWORD *) __asm__("FUN_004720d0");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");
int __cdecl opt_tail(_DWORD *first_block) __asm__("FUN_0047d3a0");

int __cdecl opt_tail(_DWORD *first_block)
{
  _BYTE extent_buffer[32]; // [esp+Ch] [ebp-B4h] BYREF
  BOOL unmatchable_exit; // [esp+2Ch] [ebp-94h]
  _DWORD *match_record; // [esp+30h] [ebp-90h]
  int split_count; // [esp+34h] [ebp-8Ch]
  int branch_point; // [esp+38h] [ebp-88h]
  _DWORD *match; // [esp+3Ch] [ebp-84h]
  int *second_pred; // [esp+40h] [ebp-80h]
  _DWORD extent[8]; // [esp+44h] [ebp-7Ch] BYREF
  int other_count; // [esp+64h] [ebp-5Ch]
  int other_index; // [esp+68h] [ebp-58h]
  unsigned int first_number; // [esp+6Ch] [ebp-54h]
  int **other_chunk; // [esp+70h] [ebp-50h]
  int *first_pred; // [esp+74h] [ebp-4Ch]
  char first_exit; // [esp+78h] [ebp-48h]
  _DWORD best_extent[8]; // [esp+7Ch] [ebp-44h] BYREF
  int chunk_count; // [esp+9Ch] [ebp-24h]
  int pred_index; // [esp+A0h] [ebp-20h]
  int join; // [esp+A4h] [ebp-1Ch]
  unsigned int pool_mark; // [esp+A8h] [ebp-18h] BYREF
  int **pred_chunk; // [esp+ACh] [ebp-14h]
  _DWORD *group; // [esp+B0h] [ebp-10h]
  int block; // [esp+B4h] [ebp-Ch]
  int block_number; // [esp+B8h] [ebp-8h]
  int changes; // [esp+BCh] [ebp-4h]

  block_number = 0;
  changes = 0;
  for ( block = (int)first_block; block; block = *(_DWORD *)block )
    *(_DWORD *)(block + 56) = ++block_number;
  if ( !opt_2e )
    return changes;
  find_block_predecessors(first_block);
  for ( block = (int)first_block; block; block = *(_DWORD *)block )
  {
    if ( (unsigned int)++poll_break_counter >= 0xA )
      poll_break();
    join = block;
    if ( *(_DWORD *)(block + 56) && *(_DWORD *)(join + 96) && *(unsigned __int16 *)(*(_DWORD *)(join + 96) + 4) >= 2u )
    {
      pool_alloc_12((int *)&pool_mark);
      tail_match_groups = 0;
      tail_match_svstk = 0;
      if ( opt_5b_function_dump )
      {
        lib_printf(str_opt_tail_finding_matches);
        print_hex_word(&debug_output_file, block);
        lib_printf(ccm1q_ref_004ae694);
        lib_fflush(&debug_output_file);
      }
      for ( pred_chunk = *(int ***)(join + 96); pred_chunk; pred_chunk = (int **)*pred_chunk )
      {
        chunk_count = *((unsigned __int16 *)pred_chunk + 2);
        for ( pred_index = 0; pred_index < chunk_count; ++pred_index )
        {
          first_pred = pred_chunk[pred_index + 2];
          if ( first_pred && first_pred != (int *)block )
          {
            first_exit = *((_BYTE *)first_pred + 36);
            unmatchable_exit = first_exit != 2 && first_exit != 1 && first_exit != 4 && first_exit != 6;
            if ( !unmatchable_exit && (*((_BYTE *)first_pred + 6) & 1) == 0 )
            {
              best_extent[1] = 0;
              first_number = first_pred[14];
              for ( other_chunk = *(int ***)(block + 96); other_chunk; other_chunk = (int **)*other_chunk )
              {
                other_count = *((unsigned __int16 *)other_chunk + 2);
                for ( other_index = 0; other_index < other_count; ++other_index )
                {
                  second_pred = other_chunk[other_index + 2];
                  if ( second_pred )
                  {
                    if ( second_pred != (int *)block && second_pred[14] > first_number )
                    {
                      qmemcpy(extent, find_extent(extent_buffer, (int)first_pred, (int)second_pred), sizeof(extent));
                      if ( extent[1] )
                      {
                        if ( best_extent[1] < extent[1] || best_extent[1] == extent[1] && best_extent[7] < extent[7] )
                          qmemcpy(best_extent, extent, sizeof(best_extent));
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
      if ( opt_5b_function_dump )
        lib_printf(str_opt_tail_pre_merging);
      if ( tail_match_groups )
      {
        changes |= 1u;
        if ( tail_match_svstk )
          tail_merged_flag |= 1u;
      }
      for ( group = (_DWORD *)tail_match_groups; group; group = (_DWORD *)*group )
      {
        split_count = 0;
        for ( match = (_DWORD *)group[2]; match; match = (_DWORD *)*match )
        {
          match_record = match;
          if ( match[1] != split_count )
          {
            branch_point = split_tail(match_record[5], match_record[6]);
            split_count = match_record[1];
            if ( opt_5b_function_dump )
            {
              lib_printf(str_opt_tail_new_branch_point, split_count);
              print_hex_word(&debug_output_file, match_record[5]);
              lib_printf(str_empty_004ae6d4);
              print_hex_word(&debug_output_file, branch_point);
              lib_printf(ccm1q_ref_004ae6dc);
              print_hex_word(&debug_output_file, match_record[6]);
              lib_printf(ccm1q_ref_004ae6e0);
              lib_fflush(&debug_output_file);
            }
          }
          redirect_tail(match_record[2], match_record[3], branch_point);
          if ( opt_5b_function_dump )
          {
            lib_printf(str_opt_tail_using_new_branch_point, split_count);
            print_hex_word(&debug_output_file, match_record[2]);
            lib_printf(ccm1q_ref_004ae70c);
            print_hex_word(&debug_output_file, match_record[3]);
            lib_printf(str_empty_004ae710);
            print_hex_word(&debug_output_file, branch_point);
            lib_printf(ccm1q_ref_004ae718);
            lib_fflush(&debug_output_file);
          }
        }
      }
      if ( opt_5b_function_dump )
      {
        lib_printf(str_opt_tail_post_merging_changes, changes);
        if ( tail_match_groups )
          dump_blocks(first_block);
      }
      vfree((char *)ccm1q_ref_004a2b58, pool_mark);
    }
  }
  return changes;
}
