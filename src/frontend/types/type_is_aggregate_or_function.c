#include "type_queries.h"

int type_is_aggregate_or_function(const SdsTypeHeader *type)
{
  int base = type_base_code(type);
  return base == CCM1Q_TYPE_KIND_STRUCT || base == SDS_BASE_CODE_ARRAY || base == SDS_BASE_CODE_FUNCTION;
}
