#include "compiler_abi.h"
#include "expression_parser.h"

SdsExpression *parse_unary_value(int parse_flags)
{
  unsigned char pending_indirection;
  SdsExpression *node = parse_unary(parse_flags, &pending_indirection);
  return apply_pending_indirection(node, &pending_indirection);
}
