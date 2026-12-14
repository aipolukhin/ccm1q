#include "record_copy.h"
#include "type_queries.h"

int derivation_kind_at(SdsTypeHeader *type, int depth);
unsigned int derivation_payload_at(SdsTypeHeader *type, int depth);

void add_type_qualifier(SdsTypeHeader *type, unsigned char base_mask, int derivation_mask)
{
  int depth = 0;
  int kind = derivation_kind_at(type, depth);
  while (kind == SDS_DERIVATION_ARRAY)
    kind = derivation_kind_at(type, ++depth);
  if (!kind) {
    type->kind_qualifiers |= base_mask;
    return;
  }
  if (kind == SDS_DERIVATION_FUNCTION)
    return;

  SdsTypeHeader original;
  copy_type_header(&original, type);
  copy_type_derivations(&original, type, 0);
  if (kind & SDS_DERIVATION_MEMBER_POINTER) {
    int payload = derivation_payload_at(&original, depth);
    set_derivation_at(type, depth, kind | derivation_mask, payload);
  } else {
    set_derivation(type, depth, kind | derivation_mask, 0);
  }
}
