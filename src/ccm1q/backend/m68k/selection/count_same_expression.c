#include "compiler_abi.h"
extern int first_same_expression;
extern int same_expression_count;
extern int __cdecl ccm_same_expression(int, int);
extern int same_expression_target;
void __cdecl count_same_expression(SdsExpression *node);

void __cdecl count_same_expression(SdsExpression *node)
{
  if ( ccm_same_expression((int)node, same_expression_target) )
  {
    if ( !same_expression_count )
      first_same_expression = (int)node;
    ++same_expression_count;
  }
}
