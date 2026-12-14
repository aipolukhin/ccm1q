#include "compiler_abi.h"
#include "scanner_tokens.h"

unsigned int expect_token(int);
unsigned int parse_expression(int);
int check_const_assignments(int);
SdsExpression *parse_parenthesized_condition(int parse_flags)
{
  int condition;

  expect_token(TOKEN_LEFT_PAREN);
  condition = parse_expression(parse_flags);
  expect_token(TOKEN_RIGHT_PAREN);
  return (SdsExpression *)check_const_assignments(condition);
}
