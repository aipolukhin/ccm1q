#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *make_address_node(SdsTypeHeader *source)
{
  SdsTypeHeader destination;

  make_pointer_type(source, &destination);
  return make_unary_node(EXPR_ADDRESS_OF, source, &destination);
}
