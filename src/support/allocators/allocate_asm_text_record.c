/* Allocate 68 bytes from the action part pool and return the output slot. */
#include "compiler_abi.h"
extern unsigned int bufd_ptrs(void *, int);
extern void *action_part_pool;
unsigned int *allocate_asm_text_record(unsigned int *allocation_out)
{
  *allocation_out = bufd_ptrs(action_part_pool, 68);
  return allocation_out;
}
