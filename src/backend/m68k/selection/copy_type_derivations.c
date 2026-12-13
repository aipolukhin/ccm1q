#include "compiler_abi.h"
extern int __cdecl derivation_entry_count(SdsTypeHeader *type_header);
extern unsigned int *__cdecl allocate_derivation_table(unsigned int *, int);
extern void *__cdecl copy_derivations(void *, void *Src, int);
void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int destination_address, int extra_entries);

void *__cdecl copy_type_derivations(SdsTypeHeader *type_header, int destination_address, int extra_entries)
{
  void *result;
  int source_entry_count;
  int derivation_index;

  *(unsigned char *)destination_address = type_header->kind_qualifiers;
  *(unsigned char *)(destination_address + 1) = type_header->derivation_count;
  if ( type_header->derivation_index <= 0 )
    derivation_index = 0;
  else
    derivation_index = type_header->derivation_index;
  if ( derivation_index )
    *(unsigned short *)(destination_address + 2) = 0;
  else
    *(unsigned short *)(destination_address + 2) = type_header->derivation_index;
  result = (void *)derivation_entry_count(type_header);
  source_entry_count = (int)result;
  if ( result || extra_entries )
  {
    allocate_derivation_table((unsigned int *)(destination_address + 4), (int)result + extra_entries);
    return copy_derivations(*(void **)(destination_address + 4), &type_header->derivation_table[derivation_index], source_entry_count);
  }
  return result;
}
