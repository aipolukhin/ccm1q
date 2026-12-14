#include "compiler_abi.h"
#include "record_copy.h"
#include "type_queries.h"

int derivation_kind_at(SdsTypeHeader *type, int index);
unsigned int derivation_payload_at(SdsTypeHeader *type, int index);

void clear_qualifiers(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask)
{
  int index = 0;
  int kind = derivation_kind_at(type, index);

  while (kind == SDS_DERIVATION_ARRAY) {
    ++index;
    kind = derivation_kind_at(type, index);
  }
  if (!kind) {
    type->kind_qualifiers &= ~base_mask;
    return;
  }
  if (kind == SDS_DERIVATION_FUNCTION)
    return;

  SdsTypeHeader original;
  copy_type_header(&original, type);
  copy_type_derivations(&original, type, 0);
  if (!(kind & SDS_DERIVATION_MEMBER_POINTER)) {
    set_derivation(type, index, kind & ~derivation_mask, 0);
    return;
  }
  int payload = derivation_payload_at(&original, index);
  set_derivation_at(type, index, kind & ~derivation_mask, payload);
}
