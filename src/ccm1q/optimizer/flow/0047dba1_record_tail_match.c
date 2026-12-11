/* 0047dba1 record_tail_match (READ: opt_tail: the best extent of a predecessor pair copied (32 bytes) into the group of its second block (tail_match_group, insert_tail_match)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl tail_match_group(_DWORD) __asm__("FUN_0047dbea");
extern _DWORD *__cdecl pool_alloc_32(_DWORD *a1) __asm__("FUN_00429edf");
extern _DWORD __cdecl insert_tail_match(int, void *) __asm__("FUN_0047dd02");
int __cdecl record_tail_match(_DWORD *extent) __asm__("FUN_0047dba1");

int __cdecl record_tail_match(_DWORD *extent)
{
  int group; // [esp+Ch] [ebp-8h]
  void *match; // [esp+10h] [ebp-4h] BYREF

  group = tail_match_group(extent[5]);
  pool_alloc_32(&match);
  qmemcpy(match, extent, 0x20u);
  return insert_tail_match(group, match);
}
