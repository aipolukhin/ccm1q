#include "compiler_abi.h"
extern int ccm1q_ref_membership;
extern int __cdecl block_in_relation(const SdsSourceFlowBlock *first, const SdsSourceFlowBlock *second);
int __cdecl relation_covers(SdsSourceFlowBlock *first);

int __cdecl relation_covers(SdsSourceFlowBlock *first)
{
  int member_index;
  unsigned int *member_chunk;
  int loop;

  loop = ccm1q_ref_membership;
  if ( (*(unsigned char *)(ccm1q_ref_membership + 24) & 2) != 0
    && !block_in_relation(first, *(const SdsSourceFlowBlock **)(ccm1q_ref_membership + 12)) )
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
