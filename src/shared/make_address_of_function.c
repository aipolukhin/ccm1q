#include "compiler_abi.h"

SdsExpression *take_address(SdsExpression *operand);
SdsExpression *make_address_of_function(int function_address)
{
  return take_address((SdsExpression *)function_address);
}
