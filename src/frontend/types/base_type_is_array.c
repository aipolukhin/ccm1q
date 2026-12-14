#include "compiler_abi.h"
#include "type_queries.h"

int base_type_is_array(const void *type_header)
{
  return type_base_code(type_header) == SDS_BASE_CODE_ARRAY;
}
