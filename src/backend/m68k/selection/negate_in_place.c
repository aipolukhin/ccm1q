#include "compiler_abi.h"
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
ccm1q_expression_view *__cdecl negate_in_place(ccm1q_expression_view *destination);

ccm1q_expression_view *__cdecl negate_in_place(ccm1q_expression_view *destination)
{
  SdsExpression *copy;
  ccm1q_expression_view *negated;

  copy = backend_copy_expression_node(destination);
  negated = (ccm1q_expression_view *)make_logical_not(copy);
  copy_words48(destination, negated);
  return destination;
}
