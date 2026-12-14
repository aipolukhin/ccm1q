#include "compiler_abi.h"
#include "expression_parser.h"

SdsExpression *parse_postfix_value(int parse_flags)
{
  unsigned char pending_indirection;
  SdsExpression *node = parse_postfix_expression(parse_flags, &pending_indirection, 0);
  return apply_pending_indirection(node, &pending_indirection);
}
