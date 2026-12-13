#include "compiler_abi.h"
int __cdecl return_memory_without_value(int return_block);

int __cdecl return_memory_without_value(int return_block)
{
  *(unsigned char *)(return_block + 36) = 6;
  *(unsigned int *)(return_block + 4) |= 8u;
  return return_block;
}
