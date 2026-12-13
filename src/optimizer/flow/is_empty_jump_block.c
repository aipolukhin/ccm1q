#include "compiler_abi.h"
extern int block_ends_in_jump(int);
int is_empty_jump_block(int block)
{
  return (*(unsigned char *)(block + 4) & 0x10) == 0 && block_ends_in_jump(block);
}
