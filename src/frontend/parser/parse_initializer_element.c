#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int cxx_begin_full_expression(void);
extern int next_token();
extern int __cdecl make_int_constant(int);
extern unsigned char *__cdecl parse_nested(int, int);
extern int unget_token();
extern int peek_token();
extern unsigned int __cdecl expect_token(int);
unsigned char *parse_initializer_element();

unsigned char *parse_initializer_element()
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
      element = (unsigned char *)make_int_constant(0);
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
      return (unsigned char *)make_int_constant(0);
    else
      return parse_nested(minimum_priority, 0);
  }
  return element;
}
