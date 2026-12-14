#include "type_queries.h"

int is_struct_or_union_type(const void *record)
{
  const SdsTypeHeader *type = record;
  int kind = type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  return !type->derivation_count &&
      (kind == CCM1Q_TYPE_KIND_STRUCT || kind == CCM1Q_TYPE_KIND_UNION);
}
