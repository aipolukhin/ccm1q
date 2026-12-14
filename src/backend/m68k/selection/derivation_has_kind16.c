#include "compiler_abi.h"
#include "type_queries.h"

int derivation_has_kind16(SdsTypeHeader *type_header)
{
  return (ccm_derivation_kind(type_header) & 0x10) != 0;
}
