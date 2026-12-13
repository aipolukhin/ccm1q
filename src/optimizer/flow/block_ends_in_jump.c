#include "compiler_abi.h"

int block_ends_in_jump(int block)
{
  return *(unsigned char *)(block + 36) == 2 || *(unsigned char *)(block + 36) == 7;
}
