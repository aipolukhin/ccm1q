/* 0047dbea tail_match_group (READ: opt_tail: the group of matches whose second block is a1 in tail_match_groups (004b9ccc), made when missing and kept by descending block number (+0x38)) */
#include "ccm1q_raw.h"
extern int tail_match_groups __asm__("DAT_004b9ccc");
extern _DWORD *__cdecl pool_alloc_12(_DWORD *a1) __asm__("FUN_00429eb7");
_DWORD *__cdecl tail_match_group(int block) __asm__("FUN_0047dbea");

_DWORD *__cdecl tail_match_group(int block)
{
  _DWORD *before; // [esp+10h] [ebp-14h]
  _DWORD *scan; // [esp+14h] [ebp-10h]
  _DWORD *group; // [esp+1Ch] [ebp-8h] BYREF
  _DWORD *last; // [esp+20h] [ebp-4h]

  for ( group = (_DWORD *)tail_match_groups; group; group = (_DWORD *)*last )
  {
    last = group;
    if ( group[1] == block )
      break;
  }
  if ( !group )
  {
    pool_alloc_12(&group);
    last = group;
    group[1] = block;
    last[2] = 0;
    before = nullptr;
    for ( scan = (_DWORD *)tail_match_groups; scan && *(_DWORD *)(scan[1] + 56) > *(_DWORD *)(block + 56); scan = (_DWORD *)*scan )
      before = scan;
    if ( before )
    {
      *group = scan;
      *before = group;
    }
    else
    {
      *group = tail_match_groups;
      tail_match_groups = (int)group;
    }
  }
  return group;
}
