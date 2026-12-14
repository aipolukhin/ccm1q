#include "compiler_abi.h"
#include "type_queries.h"

int derivation_has_kind8(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 8) != 0;
}
