/* Appends a non-null expression to a possibly empty sequence using a comma node. */
#include "compiler_abi.h"
#include "expression_operands.h"
#include "compiler_operators.h"

void append_expression_sequence(SdsExpression **sequence, SdsExpression *expression)
{
  if ( !expression )
    return;
  if ( *sequence )
    *sequence = make_comma_expression(EXPR_COMMA, (unsigned char *)*sequence, (unsigned char *)expression);
  else
    *sequence = expression;
}
