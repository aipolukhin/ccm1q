#include "compiler_abi.h"

int set_derivation_at(SdsTypeHeader *header, int entry, int kind, int payload)
{
  SdsDerivationEntry *row = &header->derivation_table[header->derivation_index + entry];
  row->kind_or_flags = kind;
  row->polymorphic_payload = payload;
  return payload;
}
