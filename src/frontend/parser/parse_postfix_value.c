#include "compiler_abi.h"
#include "expression_operands.h"

unsigned int parse_postfix_expression(int, unsigned char *, unsigned int);
int parse_postfix_value(int parse_flags)
{
  unsigned char *node;
  unsigned char pending[4];

  node = (unsigned char *)parse_postfix_expression(parse_flags, pending, 0);
  if ( pending[0] )
    return (int)make_indirection(node);
  else
    return (int)node;
}
