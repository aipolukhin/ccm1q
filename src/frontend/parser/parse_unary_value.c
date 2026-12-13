#include "compiler_abi.h"
extern SdsExpression *parse_unary(int, unsigned char *);
extern int make_indirection(unsigned char *);
int parse_unary_value(int parse_flags)
{
  SdsExpression *node;
  unsigned char pending[4];

  node = parse_unary(parse_flags, pending);
  if ( pending[0] )
    return make_indirection(node);
  else
    return (int)node;
}
