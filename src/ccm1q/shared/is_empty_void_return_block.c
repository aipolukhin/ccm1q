#include "compiler_abi.h"
int __cdecl is_empty_void_return_block(int block);

int __cdecl is_empty_void_return_block(int block)
{
  return (*(unsigned char *)(block + 4) & 0x10) == 0 && *(unsigned char *)(block + 36) == 4 && !*(unsigned int *)(block + 48);
}
