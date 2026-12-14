/* Test for an integer base kind with no remaining derivations. */
#include "type_queries.h"

int ccm_header_is_integer(const void *record)
{
  extern char integer_kinds[];
  const SdsTypeHeader *type = record;
  return !type->derivation_count && integer_kinds[type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
}
