#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_action_part_pool;
unsigned int *__cdecl allocate_action_bytes(unsigned int *result_slot, int byte_count);

unsigned int *__cdecl allocate_action_bytes(unsigned int *result_slot, int byte_count)
{
  *result_slot = bufd_ptrs(ccm1q_ref_action_part_pool, byte_count);
  return result_slot;
}
