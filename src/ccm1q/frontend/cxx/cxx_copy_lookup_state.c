#include "compiler_abi.h"
int __cdecl cxx_copy_lookup_state(void *, const void *);

/* O(n) time and O(1) space. The two bytes after the count stay untouched. */
int __cdecl cxx_copy_lookup_state(void *destination, const void *source)
{
  int count = *(const short *)source;
  *(short *)destination = (short)count;
  unsigned int *destination_entries = (unsigned int *)((char *)destination + 4);
  const unsigned int *source_entries = (const unsigned int *)((const char *)source + 4);

  for (int remaining = count; remaining > 0;)
  {
    --remaining;
    destination_entries[remaining] = source_entries[remaining];
  }
  return count < 0 ? count : 0;
}
