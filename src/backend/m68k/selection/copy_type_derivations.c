#include "compiler_abi.h"

int derivation_entry_count(SdsTypeHeader *type_header);
int *allocate_derivation_table(int *slot, short count);
void *copy_derivations(void *destination, void *source, int count);

void copy_type_derivations(SdsTypeHeader *source, SdsTypeHeader *destination, int extra_entries)
{
  destination->kind_qualifiers = source->kind_qualifiers;
  destination->derivation_count = source->derivation_count;
  int source_index = source->derivation_index > 0 ? source->derivation_index : 0;
  destination->derivation_index = source_index ? 0 : source->derivation_index;
  int count = derivation_entry_count(source);
  if (count || extra_entries) {
    allocate_derivation_table((int *)&destination->derivation_table, count + extra_entries);
    copy_derivations(destination->derivation_table, &source->derivation_table[source_index], count);
  }
}
