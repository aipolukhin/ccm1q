/* 00449413 append_index_entry (READ: appends a word to an index chunk list (head, tail), a new chunk at 62 entries) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl allocate_index_chunk(int *) __asm__("FUN_00429ca3");
int __cdecl append_index_entry(_DWORD *list, int entry_value) __asm__("FUN_00449413");

int __cdecl append_index_entry(_DWORD *list, int entry_value)
{
  int result; // eax
  int new_chunk; // [esp+Ch] [ebp-8h] BYREF
  int tail; // [esp+10h] [ebp-4h]

  if ( !list[1] )
  {
    allocate_index_chunk(list);
    list[1] = *list;
  }
  if ( *(_WORD *)(list[1] + 4) == 62 )
  {
    allocate_index_chunk(&new_chunk);
    *(_DWORD *)list[1] = new_chunk;
    list[1] = new_chunk;
  }
  tail = list[1];
  *(_DWORD *)(tail + 4 * *(unsigned __int16 *)(tail + 4) + 8) = entry_value;
  result = tail;
  ++*(_WORD *)(tail + 4);
  return result;
}
