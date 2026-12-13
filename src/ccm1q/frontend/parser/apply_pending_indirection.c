#include "compiler_abi.h"
extern int __cdecl make_indirection(unsigned char *);
int __cdecl apply_pending_indirection(unsigned char *node, unsigned char *pending);

int __cdecl apply_pending_indirection(unsigned char *node, unsigned char *pending)
{
  if ( !*pending )
    return (int)node;
  *pending = 0;
  return make_indirection(node);
}
