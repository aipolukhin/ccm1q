/* 00453e16 dissolve_loop (READ: a loop record dissolved into its parent: header and members taken (take_and_add_member), children one level up (decrement_tree_counts) in its place, unlinked) */
#include "ccm1q_raw.h"
extern _DWORD *__cdecl take_and_add_member(int, int, char, _DWORD *) __asm__("FUN_00453fff");
extern void __cdecl decrement_tree_counts(_DWORD *) __asm__("FUN_004540d4");
extern int ccm1q_ref_004b867c __asm__("DAT_004b867c");
extern int ccm1q_ref_004bd610 __asm__("DAT_004bd610");
int __cdecl dissolve_loop(int parent_record, int loop_record) __asm__("FUN_00453e16");

int __cdecl dissolve_loop(int parent_record, int loop_record)
{
  int result; // eax
  int member_index; // [esp+10h] [ebp-18h]
  int member_count; // [esp+14h] [ebp-14h]
  _DWORD *member_chunk; // [esp+18h] [ebp-10h]
  int predecessor_loop; // [esp+1Ch] [ebp-Ch]
  _DWORD *last_child; // [esp+24h] [ebp-4h]
  int sibling_walk; // [esp+24h] [ebp-4h]

  take_and_add_member(parent_record, *(_DWORD *)(loop_record + 12), *(_BYTE *)(loop_record + 24), (_DWORD *)loop_record);
  for ( member_chunk = *(_DWORD **)(loop_record + 16); member_chunk; member_chunk = (_DWORD *)*member_chunk )
  {
    member_count = member_chunk[1];
    for ( member_index = 0; member_count > member_index; ++member_index )
      take_and_add_member(parent_record, member_chunk[member_index + 2], *((_BYTE *)member_chunk + member_index + 104), (_DWORD *)loop_record);
  }
  decrement_tree_counts(*(_DWORD **)(loop_record + 8));
  for ( last_child = *(_DWORD **)(loop_record + 8); last_child && last_child[1]; last_child = (_DWORD *)last_child[1] )
    ;
  if ( last_child )
  {
    last_child[1] = *(_DWORD *)(loop_record + 4);
    *last_child = *(_DWORD *)loop_record;
    *(_DWORD *)(loop_record + 4) = *(_DWORD *)(loop_record + 8);
    if ( ccm1q_ref_004b867c == loop_record )
      ccm1q_ref_004b867c = (int)last_child;
  }
  predecessor_loop = 0;
  if ( *(_DWORD *)(loop_record + 20) == 1 )
    sibling_walk = ccm1q_ref_004bd610;
  else
    sibling_walk = *(_DWORD *)(*(_DWORD *)loop_record + 8);
  while ( sibling_walk != loop_record )
  {
    predecessor_loop = sibling_walk;
    sibling_walk = *(_DWORD *)(sibling_walk + 4);
  }
  if ( predecessor_loop )
  {
    *(_DWORD *)(predecessor_loop + 4) = *(_DWORD *)(loop_record + 4);
  }
  else if ( *(_DWORD *)(loop_record + 20) == 1 )
  {
    ccm1q_ref_004bd610 = *(_DWORD *)(loop_record + 4);
  }
  else
  {
    *(_DWORD *)(*(_DWORD *)loop_record + 8) = *(_DWORD *)(loop_record + 4);
  }
  result = loop_record;
  if ( ccm1q_ref_004b867c == loop_record )
  {
    ccm1q_ref_004b867c = predecessor_loop;
    return predecessor_loop;
  }
  return result;
}
