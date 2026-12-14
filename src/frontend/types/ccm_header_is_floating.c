/* Test for an underived float, double or long double. */
#include "type_queries.h"

int ccm_header_is_floating(const void *record)
{
  const SdsTypeHeader *type = record;
  int kind = type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  return !type->derivation_count && (kind == CCM1Q_TYPE_KIND_FLOAT ||
      kind == CCM1Q_TYPE_KIND_DOUBLE || kind == CCM1Q_TYPE_KIND_LONG_DOUBLE);
}
