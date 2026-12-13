#include "compiler_abi.h"
extern int __cdecl block_ends_in_jump(int);
int __cdecl is_empty_jump_block(int block);

int __cdecl is_empty_jump_block(int block)
{
  return (*(unsigned char *)(block + 4) & 0x10) == 0 && block_ends_in_jump(block);
}
