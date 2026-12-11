/* 0042ef6c cxx_copy_lookup_state (READ: IDA copies the signed 16-bit count and its 32-bit entries from highest index down. The pair of bytes at offset 2 is left unchanged.) */
#include "ccm1q_raw.h"
int __cdecl cxx_copy_lookup_state(void *, const void *) __asm__("FUN_0042ef6c");

/* O(n) time and O(1) space. The two bytes after the count stay untouched. */
int __cdecl cxx_copy_lookup_state(void *destination, const void *source)
{
  int count = *(const short *)source;
  *(short *)destination = (short)count;
  _DWORD *destination_entries = (_DWORD *)((char *)destination + 4);
  const _DWORD *source_entries = (const _DWORD *)((const char *)source + 4);

  for (int remaining = count; remaining > 0;)
  {
    --remaining;
    destination_entries[remaining] = source_entries[remaining];
  }
  return count < 0 ? count : 0;
}
