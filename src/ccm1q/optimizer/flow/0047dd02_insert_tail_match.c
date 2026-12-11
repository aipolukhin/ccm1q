/* 0047dd02 insert_tail_match (READ: opt_tail: a match into its group, by ascending count (+4) then ascending first block number (+0x10)) */
#include "ccm1q_raw.h"
_DWORD *__cdecl insert_tail_match(int group, _DWORD *match) __asm__("FUN_0047dd02");

_DWORD *__cdecl insert_tail_match(int group, _DWORD *match)
{
  _DWORD *scan; // [esp+Ch] [ebp-14h]
  unsigned int match_count; // [esp+10h] [ebp-10h]
  _DWORD *before; // [esp+18h] [ebp-8h]

  match_count = match[1];
  before = nullptr;
  for ( scan = *(_DWORD **)(group + 8); scan && scan[1] <= match_count && (scan[1] != match_count || scan[4] <= match[4]); scan = (_DWORD *)*scan )
    before = scan;
  *match = scan;
  if ( before )
    *before = match;
  else
    *(_DWORD *)(group + 8) = match;
  return match;
}
