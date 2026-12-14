#include "type_queries.h"

int header_is_bit_field(const void *record)
{
  const SdsTypeHeader *type = record;
  return !type->derivation_count &&
      (type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_BIT_FIELD;
}
