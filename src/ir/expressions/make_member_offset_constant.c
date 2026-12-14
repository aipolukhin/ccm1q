#include "compiler_abi.h"
#include "expression_operands.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *pointer_type);
SdsExpression *make_member_offset_constant(int member_offset, SdsTypeHeader *source)
{
  SdsTypeHeader pointer_type;

  make_pointer_type(source, &pointer_type);
  return make_typed_constant(member_offset, &pointer_type);
}
