#include "compiler_abi.h"

extern int current_invariant_loop;
int block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);
int relation_covers(SdsSourceFlowBlock *first)
{
  int member_index;
  unsigned int *member_chunk;
  int loop;

  loop = current_invariant_loop;
  if ( (*(unsigned char *)(current_invariant_loop + 24) & 2) != 0
    && !block_in_relation(first, *(const SdsSourceFlowBlock **)(current_invariant_loop + 12)) )
  {
    return 0;
  }
  for ( member_chunk = *(unsigned int **)(loop + 16); member_chunk; member_chunk = (unsigned int *)*member_chunk )
  {
    for ( member_index = 0; (signed int)member_chunk[1] > (signed int)member_index; ++member_index )
    {
      if ( (*((unsigned char *)member_chunk + member_index + 104) & 2) != 0 && !block_in_relation(first, (const SdsSourceFlowBlock *)member_chunk[member_index + 2]) )
        return 0;
    }
  }
  return 1;
}
