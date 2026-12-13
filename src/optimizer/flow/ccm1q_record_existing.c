/* Mark the block as a jump record and clear its target or pending label list. */
#include "compiler_abi.h"
int __cdecl ccm1q_record_existing(int block);

int __cdecl ccm1q_record_existing(int block)
{
  *(unsigned char *)(block + 36) = 2;
  *(unsigned int *)(block + 4) |= 8u;
  *(unsigned int *)(block + 44) = 0;
  return block;
}
