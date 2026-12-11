/* 0047a221 chunk_entry_second (READ: an iterator's entry second word: the chunk's +0x0c + 8 relative) */
#include "ccm1q_raw.h"
int __cdecl chunk_entry_second(int iterator_address) __asm__("FUN_0047a221");

int __cdecl chunk_entry_second(int iterator_address)
{
  return *(_DWORD *)(*(_DWORD *)(iterator_address + 4) + 8 * *(_DWORD *)(iterator_address + 8) + 12);
}
