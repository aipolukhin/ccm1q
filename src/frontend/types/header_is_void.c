#include "type_queries.h"

int header_is_void(const void *record)
{
  const SdsTypeHeader *type = record;
  return !type->derivation_count &&
      (type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_VOID;
}
