#include "compiler_abi.h"
#include "expression_operands.h"
#include "scanner_tokens.h"
#include "options_file.h"

int cxx_begin_full_expression(void);
int next_token(void);
unsigned char *parse_nested(int, int);
int unget_token(void);
int peek_token(void);
unsigned int expect_token(int);
unsigned char *parse_initializer_element(void)
{
  int minimum_priority;
  unsigned char *element;
  int token;

  minimum_priority = 3;
  if ( compiler_options.dialect )
  {
    minimum_priority = 2;
    cxx_begin_full_expression();
  }
  token = next_token();
  if ( token == TOKEN_LEFT_BRACE )
  {
    if ( peek_token() == TOKEN_RIGHT_BRACE )
    {
      element = (unsigned char *)(int)make_int_constant(0);
    }
    else
    {
      element = parse_nested(minimum_priority, 0);
      if ( next_token() != TOKEN_COMMA )
        unget_token();
    }
    expect_token(TOKEN_RIGHT_BRACE);
  }
  else
  {
    unget_token();
    if ( token == TOKEN_RIGHT_BRACE )
      return (unsigned char *)(int)make_int_constant(0);
    else
      return parse_nested(minimum_priority, 0);
  }
  return element;
}
