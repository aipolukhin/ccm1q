#include "compiler_abi.h"
#include "expression_operands.h"

SdsExpression *take_address(SdsExpression *operand);
SdsExpression *make_address_of_function(SdsExpression *operand)
{
  return take_address(operand);
}
