/* Appends a non-null expression to a possibly empty sequence using a comma node. Every path from the original EAX return discards it. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression);

void __cdecl append_expression_sequence(SdsExpression **sequence, SdsExpression *expression)
{
  if ( !expression )
    return;
  if ( *sequence )
    *sequence = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)*sequence, (unsigned char *)expression);
  else
    *sequence = expression;
}
