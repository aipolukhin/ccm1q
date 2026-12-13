#include "compiler_abi.h"
int __cdecl add_predecessors(int block, int delta);

int __cdecl add_predecessors(int block, int delta)
{
  *(unsigned int *)(block + 8) += delta;
  return *(unsigned int *)(block + 8);
}
