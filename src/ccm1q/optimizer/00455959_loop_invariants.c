/* 00455959 loop_invariants (READ: loop-invariant code motion of a loop: items classified over the lists DAT_004b86b8/8698/86b0/86a0, a preheader (add_preheader), move_invariant / move_invar_temp, the loop's sets solved) */
#include "ccm1q_raw.h"
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char ccm1q_ref_004a7c1c[] __asm__("DAT_004a7c1c");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern unsigned int block_set_bits __asm__("DAT_004bd63c");
extern int block_ordinal_count __asm__("DAT_004bd65c");
extern unsigned int definition_set_bits __asm__("DAT_004bd664");
extern unsigned int definition_count __asm__("DAT_004bd644");
extern _DWORD *__cdecl clear_pair(_DWORD *) __asm__("FUN_00455f26");
extern int ccm1q_ref_004b86b8 __asm__("DAT_004b86b8");
extern int ccm1q_ref_004b8698 __asm__("DAT_004b8698");
extern int ccm1q_ref_004b86b0 __asm__("DAT_004b86b0");
extern int ccm1q_ref_004b86a0 __asm__("DAT_004b86a0");
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern int __cdecl mark_items_one(int) __asm__("FUN_0045635e");
extern int __cdecl requeue_def_class_one(int) __asm__("FUN_0045630d");
extern int __cdecl queue_by_def_class(int) __asm__("FUN_00455f44");
extern BOOL __cdecl is_only_def(int) __asm__("FUN_00456486");
extern int __cdecl relation_covers(SdsSourceFlowBlockCandidate *first) __asm__("FUN_004563aa");
extern int __cdecl item_tree(int a1) __asm__("FUN_004452d4");
extern int __cdecl tree_has_75_or_80(SdsNodeCandidate *a1) __asm__("FUN_00420dda");
extern int __cdecl live_at_exit(_DWORD *) __asm__("FUN_00456835");
extern int __cdecl unlink_block_list(_DWORD *, int) __asm__("FUN_00455eb3");
extern int __cdecl append_block_list(_DWORD *, int) __asm__("FUN_00455e5a");
extern int __cdecl uses_covered(int) __asm__("FUN_004566d4");
extern int __cdecl is_simple_address(int a1) __asm__("FUN_00407c69");
extern int __cdecl add_preheader(int *, int *) __asm__("FUN_0046a850");
extern int ccm1q_ref_004b8690 __asm__("DAT_004b8690");
extern int __cdecl move_invariant(_DWORD *, _DWORD *) __asm__("FUN_0045f3e0");
extern int __cdecl move_invar_temp(_DWORD *, _DWORD *) __asm__("FUN_0045f69b");
extern int __cdecl lv_solve_loop(int, int) __asm__("FUN_00457413");
extern int __cdecl rd_solve_loop(int, int) __asm__("FUN_0046d56e");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern _DWORD __cdecl dump_blocks(int) __asm__("FUN_004720d0");
int __cdecl loop_invariants(int loop_record) __asm__("FUN_00455959");

int __cdecl loop_invariants(int loop_record)
{
  int result; // eax
  SdsNodeCandidate *invariant_expression; // eax
  _DWORD *invariant; // [esp+Ch] [ebp-40h]
  _DWORD *temp_invariant; // [esp+Ch] [ebp-40h]
  SdsNodeCandidate *candidate_tree; // [esp+10h] [ebp-3Ch]
  int temp_candidate; // [esp+14h] [ebp-38h]
  int temp_next; // [esp+18h] [ebp-34h]
  int candidate; // [esp+1Ch] [ebp-30h]
  int candidate_next; // [esp+20h] [ebp-2Ch]
  int moved_any; // [esp+24h] [ebp-28h]
  int temp_moved; // [esp+24h] [ebp-28h]
  int drained; // [esp+28h] [ebp-24h]
  int drained_next; // [esp+2Ch] [ebp-20h]
  int requeued; // [esp+30h] [ebp-1Ch]
  int requeue_index; // [esp+34h] [ebp-18h]
  int member_index; // [esp+38h] [ebp-14h]
  _DWORD *member_chunk; // [esp+3Ch] [ebp-10h]
  _DWORD *requeue_chunk; // [esp+3Ch] [ebp-10h]
  _DWORD *preheader; // [esp+48h] [ebp-4h]

  if ( block_set_bits <= block_ordinal_count || definition_set_bits <= definition_count )
    return report_warning_with_text(ccm1q_ref_004a7c1c, current_function_symbol + 48);
  clear_pair(&ccm1q_ref_004b86b8);
  clear_pair(&ccm1q_ref_004b8698);
  clear_pair(&ccm1q_ref_004b86b0);
  clear_pair(&ccm1q_ref_004b86a0);
  ccm1q_ref_004b86a8 = loop_record;
  mark_items_one(*(_DWORD *)(loop_record + 12));
  for ( member_chunk = *(_DWORD **)(loop_record + 16); member_chunk; member_chunk = (_DWORD *)*member_chunk )
  {
    for ( member_index = 0; (signed __int32)member_chunk[1] > (signed __int32)member_index; ++member_index )
      mark_items_one(member_chunk[member_index + 2]);
  }
  requeue_def_class_one(*(_DWORD *)(loop_record + 12));
  result = *(_DWORD *)(loop_record + 16);
  for ( requeue_chunk = (_DWORD *)result; requeue_chunk; requeue_chunk = (_DWORD *)*requeue_chunk )
  {
    for ( requeue_index = 0; (signed __int32)requeue_chunk[1] > (signed __int32)requeue_index; ++requeue_index )
      requeue_def_class_one(requeue_chunk[requeue_index + 2]);
    result = *requeue_chunk;
  }
  if ( ccm1q_ref_004b8698 )
  {
    do
    {
      drained = ccm1q_ref_004b8698;
      result = (int)clear_pair(&ccm1q_ref_004b8698);
      requeued = 0;
      while ( drained )
      {
        drained_next = *(_DWORD *)(drained + 64);
        requeued |= queue_by_def_class(drained);
        result = drained_next;
        drained = drained_next;
      }
    }
    while ( requeued && ccm1q_ref_004b8698 );
  }
  if ( ccm1q_ref_004b86b8 )
  {
    do
    {
      moved_any = 0;
      for ( candidate = ccm1q_ref_004b86b8; candidate; candidate = candidate_next )
      {
        candidate_next = *(_DWORD *)(candidate + 64);
        if ( *(_BYTE *)(candidate + 72) == 2 )
        {
          if ( relation_covers(*(SdsSourceFlowBlockCandidate **)(candidate + 12))
            || (invariant_expression = (SdsNodeCandidate *)item_tree(candidate), !tree_has_75_or_80(invariant_expression)) && !live_at_exit((_DWORD *)candidate) )
          {
            if ( is_only_def(candidate) )
              *(_BYTE *)(candidate + 72) = 4;
          }
        }
        if ( *(_BYTE *)(candidate + 72) == 4 && uses_covered(candidate) )
        {
          moved_any = 1;
          *(_BYTE *)(candidate + 72) = 5;
          unlink_block_list(&ccm1q_ref_004b86b8, candidate);
          append_block_list(&ccm1q_ref_004b86b0, candidate);
        }
      }
    }
    while ( moved_any && ccm1q_ref_004b86b8 );
    do
    {
      temp_moved = 0;
      result = ccm1q_ref_004b86b8;
      for ( temp_candidate = ccm1q_ref_004b86b8; temp_candidate; temp_candidate = temp_next )
      {
        temp_next = *(_DWORD *)(temp_candidate + 64);
        candidate_tree = (SdsNodeCandidate *)item_tree(temp_candidate);
        if ( definition_set_bits > definition_count
          && (*(_BYTE *)(temp_candidate + 72) == 2 || *(_BYTE *)(temp_candidate + 72) == 4)
          && !is_simple_address(candidate_tree->value_hi_or_right_20)
          && !tree_has_75_or_80(candidate_tree)
          && uses_covered(temp_candidate) )
        {
          temp_moved = 1;
          *(_BYTE *)(temp_candidate + 72) = 5;
          unlink_block_list(&ccm1q_ref_004b86b8, temp_candidate);
          append_block_list(&ccm1q_ref_004b86a0, temp_candidate);
        }
        result = temp_next;
      }
    }
    while ( temp_moved && ccm1q_ref_004b86b8 );
  }
  if ( ccm1q_ref_004b86b0 || ccm1q_ref_004b86a0 )
  {
    result = add_preheader((int *)ccm1q_ref_004b8690, (int *)ccm1q_ref_004b86a8);
    preheader = (_DWORD *)result;
    if ( result )
    {
      for ( invariant = (_DWORD *)ccm1q_ref_004b86b0; invariant; invariant = (_DWORD *)invariant[16] )
        move_invariant(preheader, invariant);
      for ( temp_invariant = (_DWORD *)ccm1q_ref_004b86a0; definition_set_bits > definition_count && temp_invariant; temp_invariant = (_DWORD *)temp_invariant[16] )
        move_invar_temp(preheader, temp_invariant);
      lv_solve_loop(ccm1q_ref_004b86a8, (int)preheader);
      rd_solve_loop(ccm1q_ref_004b86a8, (int)preheader);
      result = opt_5b_function_dump;
      if ( opt_5b_function_dump )
        return dump_blocks(ccm1q_ref_004b8690);
    }
  }
  return result;
}
