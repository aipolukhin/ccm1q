#include "type_queries.h"

int type_base_code(const void *record)
{
  const SdsTypeHeader *type = record;
  int kind = ccm_derivation_kind(type);
  int base = type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;

  switch (kind) {
  case 0:
    return base == CCM1Q_TYPE_KIND_UNION ? CCM1Q_TYPE_KIND_STRUCT : base;
  case SDS_DERIVATION_FUNCTION:
    return SDS_BASE_CODE_FUNCTION;
  case SDS_DERIVATION_ARRAY:
    return SDS_BASE_CODE_ARRAY;
  default:
    return SDS_BASE_CODE_INDIRECT;
  }
}
