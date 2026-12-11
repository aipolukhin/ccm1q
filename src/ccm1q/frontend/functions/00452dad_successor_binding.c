/* 00452dad successor_binding (READ: the binding of the edge's record (+4: find_binding_at), else by the block's branch kind (+0x24) its successors' bindings (binding_or_lookup: next, target +0x28, the table +0x34's targets until one)) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
extern _DWORD __cdecl binding_or_lookup(_DWORD, SdsSourceScopeOwnerCandidate *owner, _DWORD) __asm__("FUN_00452f62");
SdsSourceBindingCandidate *__cdecl successor_binding(_DWORD *block, int edge, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452dad");

SdsSourceBindingCandidate *__cdecl successor_binding(_DWORD *block, int edge, SdsSourceScopeOwnerCandidate *owner)
{
  int branch_binding; // eax
  int target_count; // [esp+10h] [ebp-18h]
  int target_index; // [esp+14h] [ebp-14h]
  _DWORD *target_chunk; // [esp+1Ch] [ebp-Ch]
  int selected_binding; // [esp+20h] [ebp-8h]

  if ( *(_DWORD *)(edge + 4) )
    return find_binding_at(owner, *(_DWORD *)(*(_DWORD *)(edge + 4) + 24), 1);
  switch ( *((_BYTE *)block + 36) )
  {
    case 0:
      selected_binding = 0;
      break;
    case 1:
      selected_binding = binding_or_lookup(*block, owner, 0);
      break;
    case 2:
    case 4:
    case 6:
    case 7:
      selected_binding = binding_or_lookup(block[10], owner, 0);
      break;
    case 3:
      branch_binding = binding_or_lookup(block[10], owner, 0);
      selected_binding = binding_or_lookup(*block, owner, branch_binding);
      break;
    case 5:
      selected_binding = binding_or_lookup(block[10], owner, 0);
      for ( target_chunk = *(_DWORD **)(block[13] + 4); !selected_binding && target_chunk; target_chunk = (_DWORD *)*target_chunk )
      {
        target_count = target_chunk[1];
        for ( target_index = 0; !selected_binding && target_count > target_index; ++target_index )
          selected_binding = binding_or_lookup(target_chunk[2 * target_index + 3], owner, 0);
      }
      break;
    default:
      return (SdsSourceBindingCandidate *)selected_binding;
  }
  return (SdsSourceBindingCandidate *)selected_binding;
}
