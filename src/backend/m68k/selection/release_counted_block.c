#include "compiler_abi.h"
extern int allocated_bytes;
extern void lib_free(void *Block);
void release_counted_block(int unused, void *block, int block_size)
{
  allocated_bytes -= block_size;
  lib_free(block);
}
