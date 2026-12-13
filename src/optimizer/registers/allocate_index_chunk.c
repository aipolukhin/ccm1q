#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_pool;
int *__cdecl allocate_index_chunk(int *result_slot);

int *__cdecl allocate_index_chunk(int *result_slot)
{
  int chunk;

  *result_slot = bufd_ptrs(ccm1q_ref_pool, 256);
  chunk = *result_slot;
  *(unsigned int *)chunk = 0;
  *(unsigned short *)(chunk + 4) = 0;
  return result_slot;
}
