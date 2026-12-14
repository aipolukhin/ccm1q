#include "compiler_abi.h"

int slot_flag_or_empty(int frame_slot)
{
  const SdsDerivationEntry *row = (const SdsDerivationEntry *)frame_slot;
  return (row->kind_or_flags & (SDS_DERIVATION_POINTER | SDS_DERIVATION_REFERENCE)) != 0 ||
         row->polymorphic_payload == 0;
}
