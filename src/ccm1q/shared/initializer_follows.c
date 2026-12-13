#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
extern int peek_token();
extern int cxx_constructor_initializer;
int initializer_follows();

int initializer_follows()
{
  int following_token;

  if ( !compiler_options.dialect )
    return peek_token() == TOKEN_ASSIGN;
  if ( cxx_constructor_initializer )
    return 1;
  following_token = peek_token();
  return following_token == TOKEN_ASSIGN || following_token == TOKEN_LEFT_PAREN;
}
