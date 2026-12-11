/* 004563aa relation_covers (READ: the current record's flagged members in relation with the block) */
#include "ccm1q_raw.h"
extern int ccm1q_ref_004b86a8 __asm__("DAT_004b86a8");
extern int __cdecl block_in_relation(const SdsSourceFlowBlockCandidate *first, const SdsSourceFlowBlockCandidate *second) __asm__("FUN_0043a883");
int __cdecl relation_covers(SdsSourceFlowBlockCandidate *first) __asm__("FUN_004563aa");

int __cdecl relation_covers(SdsSourceFlowBlockCandidate *first)
{
  int member_index; // [esp+Ch] [ebp-10h]
  _DWORD *member_chunk; // [esp+10h] [ebp-Ch]
  int loop; // [esp+18h] [ebp-4h]

  loop = ccm1q_ref_004b86a8;
  if ( (*(_BYTE *)(ccm1q_ref_004b86a8 + 24) & 2) != 0
    && !block_in_relation(first, *(const SdsSourceFlowBlockCandidate **)(ccm1q_ref_004b86a8 + 12)) )
  {
    return 0;
  }
  for ( member_chunk = *(_DWORD **)(loop + 16); member_chunk; member_chunk = (_DWORD *)*member_chunk )
  {
    for ( member_index = 0; (signed __int32)member_chunk[1] > (signed __int32)member_index; ++member_index )
    {
      if ( (*((_BYTE *)member_chunk + member_index + 104) & 2) != 0 && !block_in_relation(first, (const SdsSourceFlowBlockCandidate *)member_chunk[member_index + 2]) )
        return 0;
    }
  }
  return 1;
}
