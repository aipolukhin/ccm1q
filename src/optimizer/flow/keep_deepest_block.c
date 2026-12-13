#include "compiler_abi.h"
int __cdecl keep_deepest_block(int block, int candidate_loop);

int __cdecl keep_deepest_block(int block, int candidate_loop)
{
  int result;
  int current_loop;

  *(unsigned int *)(block + 4) &= ~0x400u;
  current_loop = *(unsigned int *)(block + 136);
  if ( !current_loop
    || (result = *(unsigned int *)(block + 136), (signed int)*(unsigned int *)(current_loop + 20) < (signed int)*(unsigned int *)(candidate_loop + 20)) )
  {
    *(unsigned int *)(block + 136) = candidate_loop;
    return candidate_loop;
  }
  return result;
}
