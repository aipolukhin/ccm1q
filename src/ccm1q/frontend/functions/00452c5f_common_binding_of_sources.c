/* 00452c5f common_binding_of_sources (READ: the binding of a use with a record (+8: find_binding_at at its +0x18), else the one binding all the item's sources (+0x60 chunks) agree on by location (+0x58, +0x5c), else 0) */
#include "ccm1q_raw.h"
extern SdsSourceBindingCandidate *__cdecl find_binding_at(SdsSourceScopeOwnerCandidate *owner, unsigned int bitmap_position, int list_selector) __asm__("FUN_004047fd");
SdsSourceBindingCandidate *__cdecl common_binding_of_sources(int statement, int use, SdsSourceScopeOwnerCandidate *owner) __asm__("FUN_00452c5f");

SdsSourceBindingCandidate *__cdecl common_binding_of_sources(int statement, int use, SdsSourceScopeOwnerCandidate *owner)
{
  int *source_statement; // [esp+Ch] [ebp-24h]
  SdsSourceBindingCandidate *source_binding; // [esp+14h] [ebp-1Ch]
  int source_index; // [esp+18h] [ebp-18h]
  SdsSourceBindingCandidate *common_binding; // [esp+20h] [ebp-10h]
  int **source_chunk; // [esp+24h] [ebp-Ch]
  char first_source_pending; // [esp+28h] [ebp-8h]

  if ( *(_DWORD *)(use + 8) )
    return find_binding_at(owner, *(_DWORD *)(*(_DWORD *)(use + 8) + 24), 1);
  first_source_pending = 1;
  common_binding = nullptr;
  for ( source_chunk = *(int ***)(statement + 96); source_chunk; source_chunk = (int **)*source_chunk )
  {
    for ( source_index = 0; *((unsigned __int16 *)source_chunk + 2) > source_index; ++source_index )
    {
      source_statement = source_chunk[source_index + 2];
      source_binding = find_binding_at(owner, *(_DWORD *)(source_statement[7] + 24), 1);
      if ( source_binding || (int *)statement != source_statement )
      {
        if ( first_source_pending )
        {
          common_binding = source_binding;
          first_source_pending = 0;
        }
        else if ( !common_binding || !source_binding || common_binding->location_value != source_binding->location_value || common_binding->location_class != source_binding->location_class )
        {
          return nullptr;
        }
      }
    }
  }
  return common_binding;
}
