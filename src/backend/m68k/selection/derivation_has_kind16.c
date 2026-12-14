#include "compiler_abi.h"
#include "type_queries.h"

int derivation_has_kind16(const void *type_header)
{
  return (ccm_derivation_kind(type_header) & SDS_DERIVATION_MEMBER_POINTER) != 0;
}
