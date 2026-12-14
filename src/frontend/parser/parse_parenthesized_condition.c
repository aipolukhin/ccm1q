#include "compiler_abi.h"
#include "expression_operands.h"
#include "scanner_tokens.h"

unsigned int expect_token(int);
unsigned int parse_expression(int);
SdsExpression *parse_parenthesized_condition(int parse_flags)
{
  SdsExpression *condition;

  expect_token(TOKEN_LEFT_PAREN);
  condition = (SdsExpression *)parse_expression(parse_flags);
  expect_token(TOKEN_RIGHT_PAREN);
  return check_const_assignments(condition);
}
