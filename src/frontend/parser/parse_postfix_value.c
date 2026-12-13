#include "compiler_abi.h"
extern unsigned int __cdecl parse_postfix_expression(int, unsigned char *, unsigned int);
extern int __cdecl make_indirection(unsigned char *);
int __cdecl parse_postfix_value(int parse_flags);

int __cdecl parse_postfix_value(int parse_flags)
{
  unsigned char *node;
  unsigned char pending[4];

  node = (unsigned char *)parse_postfix_expression(parse_flags, pending, 0);
  if ( pending[0] )
    return make_indirection(node);
  else
    return (int)node;
}
