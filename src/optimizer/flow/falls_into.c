#include "compiler_abi.h"
int __cdecl falls_into(unsigned int *block, int next_block);

int __cdecl falls_into(unsigned int *block, int next_block)
{
  return *block == next_block;
}
