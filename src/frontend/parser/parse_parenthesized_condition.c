#include "compiler_abi.h"
#include "scanner_tokens.h"
extern unsigned int expect_token(int);
extern unsigned int parse_expression(int);
extern int check_const_assignments(int);
int parse_parenthesized_condition(int parse_flags)
{
  int condition;

  expect_token(TOKEN_LEFT_PAREN);
  condition = parse_expression(parse_flags);
  expect_token(TOKEN_RIGHT_PAREN);
  return check_const_assignments(condition);
}
