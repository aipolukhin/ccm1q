#include "compiler_abi.h"

int set_derivation(SdsTypeHeader *header, int entry, int kind, int payload)
{
  SdsDerivationEntry *row;

  if (header->derivation_index >= 0) {
    row = &header->derivation_table[header->derivation_index + entry];
  } else {
    if (!entry) {
      header->derivation_index = -(short)kind;
      return -kind;
    }
    row = &header->derivation_table[entry - 1];
  }
  row->kind_or_flags = kind;
  row->polymorphic_payload = payload;
  return payload;
}
