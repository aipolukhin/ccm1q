#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_tokens.h"

int next_token(void);
int unget_token(void);
extern char str_missing[];
int expect_token(int expected)
{
  int result;
  char character;

  result = next_token();
  if ( result != expected )
  {
    unget_token();
    switch ( expected )
    {
      case TOKEN_LEFT_PAREN:
        character = '(';
        break;
      case TOKEN_RIGHT_PAREN:
        character = ')';
        break;
      case TOKEN_RIGHT_BRACKET:
        character = ']';
        break;
      case TOKEN_SEMICOLON:
        character = ';';
        break;
      case TOKEN_LEFT_BRACE:
        character = '{';
        break;
      case TOKEN_RIGHT_BRACE:
        character = '}';
        break;
      case TOKEN_COLON:
        character = ':';
        break;
      case TOKEN_COMMA:
        character = ',';
        break;
      default:
        character = ' ';
        break;
    }
    return report_error_with_value(str_missing, character);
  }
  return result;
}
