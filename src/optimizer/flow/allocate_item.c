#include "compiler_abi.h"
#include "memory_options.h"

extern SdsVirtualPool *action_part_pool;
unsigned int clear_quad_block(int);
unsigned int clear_quad(int);
int *allocate_item(int *output_slot)
{
  int item;

  *output_slot = bufd_ptrs(action_part_pool, 76);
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
