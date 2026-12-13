#include "compiler_abi.h"

int falls_into(unsigned int *block, int next_block)
{
  return *block == next_block;
}
