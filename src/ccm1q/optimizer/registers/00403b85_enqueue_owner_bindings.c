/* 00403b85 enqueue_owner_bindings (READ: prepends every owner binding without a placement into the cost order) */
#include "ccm1q_raw.h"
extern SdsSourceScopeOwnerCandidate *scope_owner_list __asm__("DAT_004bd650");
extern _DWORD *__cdecl ccm1q_cost_prepend(_DWORD *, int) __asm__("FUN_00403cbd");
int enqueue_owner_bindings() __asm__("FUN_00403b85");

int enqueue_owner_bindings()
{
  int result; // eax
  _DWORD *first_chain_binding; // [esp+Ch] [ebp-10h]
  _DWORD *second_chain_binding; // [esp+Ch] [ebp-10h]
  int owner; // [esp+14h] [ebp-8h]

  result = scope_owner_list;
  for ( owner = scope_owner_list; owner; owner = *(_DWORD *)owner )
  {
    if ( *(_DWORD *)(owner + 32) == -1 && (*(_BYTE *)(owner + 20) & 0x24) == 0 )
    {
      if ( *(_DWORD *)(owner + 36) && (*(_BYTE *)(*(_DWORD *)(owner + 36) + 9) & 3) != 0 )
        *(_DWORD *)(*(_DWORD *)(owner + 36) + 8) |= 0x20000u;
    }
    else if ( *(_DWORD *)(owner + 92) || *(_DWORD *)(owner + 88) )
    {
      *(_DWORD *)(*(_DWORD *)(owner + 36) + 8) |= 0x20000u;
    }
    for ( first_chain_binding = *(_DWORD **)(owner + 92); first_chain_binding; first_chain_binding = (_DWORD *)first_chain_binding[1] )
    {
      if ( !first_chain_binding[8] )
        ccm1q_cost_prepend(first_chain_binding, 0);
    }
    for ( second_chain_binding = *(_DWORD **)(owner + 88); second_chain_binding; second_chain_binding = (_DWORD *)second_chain_binding[1] )
    {
      if ( !second_chain_binding[8] )
        ccm1q_cost_prepend(second_chain_binding, 0);
    }
    result = *(_DWORD *)owner;
  }
  return result;
}
