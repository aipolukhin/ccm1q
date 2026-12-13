#include "compiler_abi.h"
extern SdsExpression *take_address(int function_address);
SdsExpression *make_address_of_function(int function_address)
{
  return take_address(function_address);
}
