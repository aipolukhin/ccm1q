#include "compiler_abi.h"
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *ccm1q_ref_action_part_pool;
extern unsigned int __cdecl clear_quad_block(int);
extern unsigned int __cdecl clear_quad(int);
int *__cdecl allocate_item(int *output_slot);

int *__cdecl allocate_item(int *output_slot)
{
  int item;

  *output_slot = bufd_ptrs(ccm1q_ref_action_part_pool, 76);
  item = *output_slot;
  *(unsigned int *)(item + 24) = -1;
  *(unsigned int *)(item + 12) = 0;
  clear_quad_block(item + 32);
  clear_quad(item + 48);
  *(unsigned int *)(item + 28) = 0;
  *(unsigned int *)(item + 64) = 0;
  *(unsigned int *)(item + 68) = 0;
  *(unsigned char *)(item + 72) = 0;
  return output_slot;
}
