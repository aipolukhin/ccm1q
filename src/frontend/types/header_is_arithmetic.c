#include "compiler_abi.h"
#include "type_queries.h"

int header_is_arithmetic(SdsTypeHeader *type_header)
{
  return ccm_header_is_integer(type_header) || ccm_header_is_floating(type_header);
}
