#include "compiler_abi.h"
extern int __cdecl derivation_entry_count(SdsTypeHeader *type_header);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern int __cdecl set_derivation(int, int, int, int);
extern void *__cdecl copy_derivations(void *, void *Src, int);
void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);

void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination)
{
  int needs_descriptor_entry;
  int source_entry_count;

  source_entry_count = derivation_entry_count(source);
  destination->kind_qualifiers = source->kind_qualifiers;
  destination->derivation_count = source->derivation_count + 1;
  if ( (source->derivation_count || source_entry_count) && source->derivation_index )
  {
    needs_descriptor_entry = (destination->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) >= 9 && (destination->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) <= 0xC;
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
