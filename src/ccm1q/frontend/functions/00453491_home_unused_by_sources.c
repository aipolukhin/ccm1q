/* 00453491 home_unused_by_sources (READ: true when no binding of the use's record (+8; a +0x18 of 1 false) or of the item's sources (+0x60 chunks) sits at the home (location +0x58 the place, +0x5c 97 for a register kind 1, else 96); no record nor sources false) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
BOOL __cdecl home_unused_by_sources(int statement, int use, SdsSourceScopeOwnerCandidate *owner, int home_kind, int home_location) __asm__("FUN_00453491");

BOOL __cdecl home_unused_by_sources(int statement, int use, SdsSourceScopeOwnerCandidate *owner, int home_kind, int home_location)
{
  int source_index; // [esp+14h] [ebp-18h]
  int **source_chunk; // [esp+1Ch] [ebp-10h]
  SdsSourceBindingCandidate *direct_binding; // [esp+20h] [ebp-Ch]
  SdsSourceBindingCandidate *source_binding; // [esp+20h] [ebp-Ch]
  char location_class; // [esp+24h] [ebp-8h]

  if ( home_kind == 1 )
    location_class = 97;
  else
    location_class = 96;
  if ( *(_DWORD *)(use + 8) )
  {
    if ( *(_DWORD *)(use + 24) == 1 )
    {
      return 0;
    }
    else
    {
      direct_binding = find_binding_at(owner, *(_DWORD *)(*(_DWORD *)(use + 8) + 24), 1);
      return !direct_binding || direct_binding->location_value != home_location || (char)direct_binding->location_class != location_class;
    }
  }
  else if ( *(_DWORD *)(statement + 96) )
  {
    for ( source_chunk = *(int ***)(statement + 96); source_chunk; source_chunk = (int **)*source_chunk )
    {
      for ( source_index = 0; *((unsigned __int16 *)source_chunk + 2) > source_index; ++source_index )
      {
        source_binding = find_binding_at(owner, *(_DWORD *)(source_chunk[source_index + 2][7] + 24), 1);
        if ( source_binding && source_binding->location_value == home_location && (char)source_binding->location_class == location_class )
          return 0;
      }
    }
    return 1;
  }
  else
  {
    return 0;
  }
}
