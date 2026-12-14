/* Gives the leading node a pointer type and pairs it with the requested offset expression. */
#include "compiler_abi.h"

SdsExpression *make_member_offset_constant(unsigned int, SdsTypeHeader *source);
SdsExpression *make_addition_expression(SdsExpression *first, SdsExpression *second);
SdsExpression *cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type)
{
  SdsExpression *offset_expression;

  first->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
  first->type_header.derivation_count = 1;
  first->type_header.derivation_index = -4;
  offset_expression = make_member_offset_constant(byte_offset, offset_type);
  return make_addition_expression((SdsExpression *)first, (SdsExpression *)offset_expression);
}
