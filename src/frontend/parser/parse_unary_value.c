#include "compiler_abi.h"
#include "expression_operands.h"

SdsExpression *parse_unary(int, unsigned char *);
int parse_unary_value(int parse_flags)
{
  SdsExpression *node;
  unsigned char pending[4];

  node = parse_unary(parse_flags, pending);
  if ( pending[0] )
    return (int)make_indirection(node);
  else
    return (int)node;
}
