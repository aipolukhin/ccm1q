#include "compiler_abi.h"
int __cdecl block_is_empty(int block);

int __cdecl block_is_empty(int block)
{
  return (*(unsigned char *)(block + 4) & 0x10) == 0;
}
