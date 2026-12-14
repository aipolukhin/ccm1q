#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "expression_parser.h"
#include "expression_operands.h"
#include "scanner_tokens.h"

SdsExpression *parse_parenthesized_condition(int parse_flags)
{
  SdsExpression *condition;

  expect_token(TOKEN_LEFT_PAREN);
  condition = parse_expression(parse_flags);
  expect_token(TOKEN_RIGHT_PAREN);
  return check_const_assignments(condition);
}
