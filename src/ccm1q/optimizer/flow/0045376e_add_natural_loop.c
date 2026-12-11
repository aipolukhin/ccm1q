/* 0045376e add_natural_loop (READ: find_loops' natural loop of a back edge: members by predecessors from the edge's block, same-header loops dissolved or deepened, the new loop placed in the loop tree, exits flagged, keep_deepest_block) */
#include "ccm1q_raw.h"
extern int *__cdecl allocate_block28_44(int *a1) __asm__("FUN_00429e3c");
extern int ccm1q_ref_004b8678 __asm__("DAT_004b8678");
extern int __cdecl add_member_listed(int, int, int) __asm__("FUN_00453bd1");
extern int __cdecl dissolve_loop(int, int) __asm__("FUN_00453e16");
extern int __cdecl has_unmarked_member(int) __asm__("FUN_00454120");
extern BOOL __cdecl same_word_0c(int, int) __asm__("FUN_00454097");
extern int __cdecl all_members_listed(int, int) __asm__("FUN_00453d0f");
extern int ccm1q_ref_004b867c __asm__("DAT_004b867c");
extern int ccm1q_ref_004bd610 __asm__("DAT_004bd610");
extern int __cdecl is_mem_exit(int) __asm__("FUN_004541a1");
extern int __cdecl keep_deepest_block(int, int) __asm__("FUN_0045404b");
_DWORD *__cdecl add_natural_loop(int header_block, int back_block) __asm__("FUN_0045376e");

_DWORD *__cdecl add_natural_loop(int header_block, int back_block)
{
  _DWORD *result; // eax
  int deep_index; // [esp+Ch] [ebp-40h]
  int member_index; // [esp+10h] [ebp-3Ch]
  int next_sibling; // [esp+14h] [ebp-38h]
  _DWORD *outer_loop; // [esp+18h] [ebp-34h]
  int pred_index; // [esp+1Ch] [ebp-30h]
  int popped_block; // [esp+20h] [ebp-2Ch]
  int **pred_chunk_view; // [esp+24h] [ebp-28h]
  _DWORD *new_loop; // [esp+28h] [ebp-24h] BYREF
  _DWORD *member_chunk; // [esp+2Ch] [ebp-20h]
  _DWORD *previous_sibling; // [esp+30h] [ebp-1Ch]
  _DWORD *header_loop; // [esp+34h] [ebp-18h]
  _DWORD *member_chunk_view; // [esp+38h] [ebp-14h]
  _DWORD *loop_view; // [esp+3Ch] [ebp-10h]
  _DWORD *same_header_loop; // [esp+40h] [ebp-Ch]
  int *pred_chunk; // [esp+44h] [ebp-8h]
  _DWORD *next_loop; // [esp+48h] [ebp-4h]

  allocate_block28_44((int *)&new_loop);
  loop_view = new_loop;
  new_loop[3] = header_block;
  *((_BYTE *)loop_view + 24) = back_block == header_block;
  loop_view[4] = 0;
  ccm1q_ref_004b8678 = 0;
  *(_DWORD *)(header_block + 4) |= 0x400u;
  add_member_listed((int)new_loop, back_block, 1);
  while ( ccm1q_ref_004b8678 )
  {
    popped_block = ccm1q_ref_004b8678;
    ccm1q_ref_004b8678 = *(_DWORD *)(ccm1q_ref_004b8678 + 132);
    for ( pred_chunk = *(int **)(popped_block + 96); pred_chunk; pred_chunk = *pred_chunk_view )
    {
      pred_chunk_view = (int **)pred_chunk;
      for ( pred_index = 0; *((unsigned __int16 *)pred_chunk_view + 2) > pred_index; ++pred_index )
        add_member_listed((int)new_loop, (int)pred_chunk_view[pred_index + 2], 0);
    }
  }
  for ( header_loop = *(_DWORD **)(header_block + 136); header_loop && same_word_0c((int)header_loop, (int)new_loop) && !all_members_listed((int)header_loop, (int)new_loop); header_loop = next_loop )
  {
    next_loop = (_DWORD *)*header_loop;
    if ( has_unmarked_member((int)header_loop) )
      dissolve_loop((int)new_loop, (int)header_loop);
    else
      ++header_loop[5];
  }
  while ( header_loop && !all_members_listed((int)header_loop, (int)new_loop) )
    header_loop = (_DWORD *)*header_loop;
  loop_view = new_loop;
  new_loop[2] = 0;
  if ( header_loop )
  {
    outer_loop = header_loop;
    loop_view[1] = header_loop[2];
    outer_loop[2] = new_loop;
    *loop_view = header_loop;
    loop_view[5] = outer_loop[5] + 1;
    same_header_loop = new_loop;
  }
  else
  {
    if ( ccm1q_ref_004bd610 )
      *(_DWORD *)(ccm1q_ref_004b867c + 4) = new_loop;
    else
      ccm1q_ref_004bd610 = (int)new_loop;
    loop_view[1] = 0;
    *loop_view = 0;
    loop_view[5] = 1;
    ccm1q_ref_004b867c = (int)new_loop;
    same_header_loop = (_DWORD *)ccm1q_ref_004bd610;
  }
  previous_sibling = nullptr;
  while ( same_header_loop && (new_loop == same_header_loop || !same_word_0c((int)new_loop, (int)same_header_loop)) )
  {
    previous_sibling = same_header_loop;
    same_header_loop = (_DWORD *)same_header_loop[1];
  }
  if ( same_header_loop )
  {
    next_sibling = same_header_loop[1];
    if ( previous_sibling )
    {
      previous_sibling[1] = next_sibling;
    }
    else if ( new_loop[5] == 1 )
    {
      ccm1q_ref_004bd610 = same_header_loop[1];
    }
    else
    {
      *(_DWORD *)(*same_header_loop + 8) = next_sibling;
    }
    if ( (_DWORD *)ccm1q_ref_004b867c == same_header_loop )
      ccm1q_ref_004b867c = (int)previous_sibling;
    *same_header_loop = new_loop;
    same_header_loop[1] = 0;
    new_loop[2] = same_header_loop;
  }
  if ( is_mem_exit(header_block) )
    *((_BYTE *)loop_view + 24) |= 2u;
  for ( member_chunk = (_DWORD *)loop_view[4]; member_chunk; member_chunk = (_DWORD *)*member_chunk_view )
  {
    member_chunk_view = member_chunk;
    for ( member_index = 0; (signed __int32)member_chunk_view[1] > (signed __int32)member_index; ++member_index )
    {
      if ( is_mem_exit(member_chunk_view[member_index + 2]) )
        *((_BYTE *)member_chunk + member_index + 104) |= 2u;
    }
  }
  keep_deepest_block(header_block, (int)new_loop);
  result = (_DWORD *)new_loop[4];
  for ( member_chunk = result; member_chunk; member_chunk = (_DWORD *)*member_chunk_view )
  {
    member_chunk_view = member_chunk;
    for ( deep_index = 0; (signed __int32)member_chunk_view[1] > (signed __int32)deep_index; ++deep_index )
      keep_deepest_block(member_chunk_view[deep_index + 2], (int)new_loop);
    result = (_DWORD *)*member_chunk_view;
  }
  return result;
}
