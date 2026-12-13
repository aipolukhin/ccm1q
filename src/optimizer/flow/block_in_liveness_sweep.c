#include "compiler_abi.h"
extern int liveness_sweep_header;
extern int list_contains(unsigned int *, int);
extern int liveness_sweep_block_list;
int block_in_liveness_sweep(int block)
{
  return liveness_sweep_header == block || list_contains((unsigned int *)liveness_sweep_block_list, block);
}
