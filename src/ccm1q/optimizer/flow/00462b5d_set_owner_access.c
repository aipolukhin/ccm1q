/* 00462b5d set_owner_access (READ: an owner's access kind (+0x30) and pair (+0x38/+0x3c); kind 18: the expression's owner (+0x34, the expression's +0xc) given kind 16 and the second pair) */
#include "ccm1q_raw.h"
extern SdsSourceScopeOwnerCandidate *__cdecl ccm_get_expression_owner(SdsNodeCandidate *expression, signed __int8 flags, void *source_record) __asm__("FUN_00462843");
void __cdecl set_owner_access(int access_owner, char access_kind, _DWORD *access_pair, SdsNodeCandidate *expression, int inner_pair) __asm__("FUN_00462b5d");

void __cdecl set_owner_access(int access_owner, char access_kind, _DWORD *access_pair, SdsNodeCandidate *expression, int inner_pair)
{
  int pair_high; // eax
  SdsSourceScopeOwnerCandidate *inner_owner; // [esp+Ch] [ebp-8h]

  if ( access_owner )
  {
    *(_BYTE *)(access_owner + 48) = access_kind;
    pair_high = access_pair[1];
    *(_DWORD *)(access_owner + 56) = *access_pair;
    *(_DWORD *)(access_owner + 60) = pair_high;
    if ( access_kind == 18 )
    {
      inner_owner = ccm_get_expression_owner(expression, *(_BYTE *)(access_owner + 20) & 4, *(void **)(access_owner + 36));
      expression->rewrite_owner_0c = (unsigned int)inner_owner;
      set_owner_access(inner_owner, 16, inner_pair, nullptr, 0);
      *(_DWORD *)(access_owner + 52) = inner_owner;
    }
    else
    {
      *(_DWORD *)(access_owner + 52) = 0;
    }
  }
}
