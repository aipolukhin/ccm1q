/* 0047a201 chunk_entry_first (READ: an iterator's (chmake: index, chunk, relative, owner) entry first word: the chunk's +8 + 8 relative) */
#include "ccm1q_raw.h"
int __cdecl chunk_entry_first(int iterator_address) __asm__("FUN_0047a201");

int __cdecl chunk_entry_first(int iterator_address)
{
  return *(_DWORD *)(*(_DWORD *)(iterator_address + 4) + 8 * *(_DWORD *)(iterator_address + 8) + 8);
}
