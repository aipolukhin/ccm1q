#include "compiler_abi.h"
extern char address_conversion;
extern SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type)
{
  address_conversion = 1;
  return backend_convert_expression_type(node, target_type);
}
