#include "type_queries.h"

int plain_tagged_type(const SdsTypeHeader *type)
{
  int base_kind = type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  return !type->derivation_count &&
         (base_kind == CCM1Q_TYPE_KIND_STRUCT || base_kind == CCM1Q_TYPE_KIND_UNION ||
          base_kind == CCM1Q_TYPE_KIND_ENUM);
}
