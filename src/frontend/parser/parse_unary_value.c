#include "compiler_abi.h"
extern SdsExpression *__cdecl parse_unary(int, unsigned char *);
extern int __cdecl make_indirection(unsigned char *);
int __cdecl parse_unary_value(int parse_flags);

int __cdecl parse_unary_value(int parse_flags)
{
  SdsExpression *node;
  unsigned char pending[4];

  node = parse_unary(parse_flags, pending);
  if ( pending[0] )
    return make_indirection(node);
  else
    return (int)node;
}
