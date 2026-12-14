#include "compiler_abi.h"
#include "expression_operands.h"

int apply_pending_indirection(unsigned char *node, unsigned char *pending)
{
  if ( !*pending )
    return (int)node;
  *pending = 0;
  return (int)make_indirection(node);
}
