#include "compiler_abi.h"
#include "type_queries.h"

int header_is_function(SdsTypeHeader *type_header)
{
  return ccm_derivation_kind(type_header) == 2;
}
