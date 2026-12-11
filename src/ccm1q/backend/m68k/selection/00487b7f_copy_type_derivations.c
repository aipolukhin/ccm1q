/* 00487b7f copy_type_derivations (READ: a header copy with its own table of the entries (and room)) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern void *__cdecl copy_derivations(void *, void *Src, int) __asm__("FUN_004291b8");
void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int destination_address, int extra_entries) __asm__("FUN_00487b7f");

void *__cdecl copy_type_derivations(SdsTypeHeaderCandidate *type_header, int destination_address, int extra_entries)
{
  void *result; // eax
  int source_entry_count; // [esp+Ch] [ebp-8h]
  int derivation_index; // [esp+10h] [ebp-4h]

  *(_BYTE *)destination_address = type_header->kind_qualifiers;
  *(_BYTE *)(destination_address + 1) = type_header->derivation_count;
  if ( type_header->derivation_index <= 0 )
    derivation_index = 0;
  else
    derivation_index = type_header->derivation_index;
  if ( derivation_index )
    *(_WORD *)(destination_address + 2) = 0;
  else
    *(_WORD *)(destination_address + 2) = type_header->derivation_index;
  result = (void *)derivation_entry_count(type_header);
  source_entry_count = (int)result;
  if ( result || extra_entries )
  {
    allocate_derivation_table((_DWORD *)(destination_address + 4), (int)result + extra_entries);
    return copy_derivations(*(void **)(destination_address + 4), &type_header->derivation_table[derivation_index], source_entry_count);
  }
  return result;
}
