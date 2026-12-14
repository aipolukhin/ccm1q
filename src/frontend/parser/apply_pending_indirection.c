#include "compiler_abi.h"
#include "expression_parser.h"
#include "expression_operands.h"

SdsExpression *apply_pending_indirection(SdsExpression *node, unsigned char *pending)
{
  if ( !*pending )
    return node;
  *pending = 0;
  return make_indirection(node);
}
