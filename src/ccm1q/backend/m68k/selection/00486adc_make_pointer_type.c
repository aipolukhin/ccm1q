/* 00486adc make_pointer_type (READ: destination = pointer to source: count + 1, the inline form (index -4, the source table) unless the source has derivations at a nonzero index or is a struct/union, else a fresh table with entry 0 a pointer (kind 4)) */
#include "ccm1q_raw.h"
extern int __cdecl derivation_entry_count(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00487afe");
extern _DWORD *__cdecl allocate_derivation_table(_DWORD *, int) __asm__("FUN_004297e0");
extern int __cdecl set_derivation(int, int, int, int) __asm__("FUN_004858ba");
extern void *__cdecl copy_derivations(void *, void *Src, int) __asm__("FUN_004291b8");
void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");

void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination)
{
  BOOL needs_descriptor_entry; // [esp+Ch] [ebp-8h]
  int source_entry_count; // [esp+10h] [ebp-4h]

  source_entry_count = derivation_entry_count(source);
  destination->kind_qualifiers = source->kind_qualifiers;
  destination->derivation_count = source->derivation_count + 1;
  if ( (source->derivation_count || source_entry_count) && source->derivation_index )
  {
    needs_descriptor_entry = (destination->kind_qualifiers & 0xFu) >= 9 && (destination->kind_qualifiers & 0xFu) <= 0xC;
    allocate_derivation_table(&destination->derivation_table, needs_descriptor_entry + destination->derivation_count);
    destination->derivation_index = 0;
    set_derivation((int)destination, 0, 4, 0);
    if ( source->derivation_count && source->derivation_index < 0 )
    {
      set_derivation((int)destination, 1, -source->derivation_index, 0);
      if ( source_entry_count )
        copy_derivations(&destination->derivation_table[2], source->derivation_table, source_entry_count);
    }
    else if ( source_entry_count )
    {
      copy_derivations(&destination->derivation_table[1], &source->derivation_table[source->derivation_index], source_entry_count);
    }
  }
  else
  {
    destination->derivation_table = source->derivation_table;
    destination->derivation_index = -4;
  }
}
