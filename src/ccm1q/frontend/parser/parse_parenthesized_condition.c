#include "compiler_abi.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl expect_token(int);
extern unsigned int __cdecl parse_expression(int);
extern int __cdecl check_const_assignments(int);
int __cdecl parse_parenthesized_condition(int parse_flags);

int __cdecl parse_parenthesized_condition(int parse_flags)
{
  int condition;

  expect_token(TOKEN_LEFT_PAREN);
  condition = parse_expression(parse_flags);
  expect_token(TOKEN_RIGHT_PAREN);
  return check_const_assignments(condition);
}
