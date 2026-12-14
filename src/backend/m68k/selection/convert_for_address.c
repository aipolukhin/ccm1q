#include "compiler_abi.h"
#include "expression_operands.h"

extern char address_conversion;
SdsExpression *convert_for_address(SdsExpression *node, SdsTypeHeader *target_type)
{
  address_conversion = 1;
  return backend_convert_expression_type(node, target_type);
}
