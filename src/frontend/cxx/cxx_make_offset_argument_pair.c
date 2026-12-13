/* Gives the leading node a pointer type and pairs it with the requested offset expression. */
#include "compiler_abi.h"
extern SdsExpression *__cdecl make_member_offset_constant(unsigned int, SdsTypeHeader *source);
extern ccm1q_expression_view *__cdecl make_addition_expression(ccm1q_expression_view *first, ccm1q_expression_view *second);
ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);

ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type)
{
  SdsExpression *offset_expression;

  first->type_header.kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
  first->type_header.derivation_count = 1;
  first->type_header.derivation_index = -4;
  offset_expression = make_member_offset_constant(byte_offset, offset_type);
  return make_addition_expression((ccm1q_expression_view *)first, (ccm1q_expression_view *)offset_expression);
}
