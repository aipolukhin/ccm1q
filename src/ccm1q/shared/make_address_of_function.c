#include "compiler_abi.h"
extern SdsExpression *__cdecl take_address(int function_address);
SdsExpression *__cdecl make_address_of_function(int function_address);

SdsExpression *__cdecl make_address_of_function(int function_address)
{
  return take_address(function_address);
}
