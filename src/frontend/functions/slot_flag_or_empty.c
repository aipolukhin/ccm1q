#include "compiler_abi.h"
#include "declarator_types.h"

int slot_flag_or_empty(const SdsDerivationEntry *row)
{
  return (row->kind_or_flags & (SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE)) != 0 ||
         row->polymorphic_payload == 0;
}
