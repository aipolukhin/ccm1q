#include "type_queries.h"

int header_is_pointer(const void *record)
{
  return (ccm_derivation_kind(record) & SDS_DERIVATION_POINTER) != 0;
}
