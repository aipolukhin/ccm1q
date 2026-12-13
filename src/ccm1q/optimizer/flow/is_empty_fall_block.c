#include "compiler_abi.h"
int __cdecl is_empty_fall_block(int block);

int __cdecl is_empty_fall_block(int block)
{
  return (*(unsigned char *)(block + 4) & 0x10) == 0 && (*(unsigned char *)(block + 36) == 1 || !*(unsigned char *)(block + 36));
}
