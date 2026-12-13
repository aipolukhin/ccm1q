#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *bitmap_pool;
unsigned int *__cdecl allocate_bitmap(unsigned int *result_slot, int words);

unsigned int *__cdecl allocate_bitmap(unsigned int *result_slot, int words)
{
  *result_slot = bufd_ptrs(bitmap_pool, 4 * words - 4 + 12);
  return result_slot;
}
