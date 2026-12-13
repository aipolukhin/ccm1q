/* Scans pointer, qualification and suffix tokens to distinguish a declarator from an expression. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int next_token();
extern int cxx_scan_declarator_brackets(void);
int __cdecl cxx_scan_declarator_tokens(int open_parentheses);

int __cdecl cxx_scan_declarator_tokens(int open_parentheses)
{
  int result;
  int bracket_kind;
  int first_token;
  int suffix_token;
  int qualified_token;

  first_token = next_token();
  while ( first_token == TOKEN_STAR || first_token == TOKEN_AMPERSAND || first_token == TOKEN_LEFT_PAREN )
  {
    if ( first_token == TOKEN_LEFT_PAREN )
    {
      ++open_parentheses;
      first_token = next_token();
    }
    else
    {
      first_token = next_token();
      if ( first_token == TOKEN_KEYWORD_CONST || first_token == TOKEN_KEYWORD_VOLATILE )
        return 1;
    }
  }
  if ( first_token == TOKEN_KEYWORD_CONST || first_token == TOKEN_KEYWORD_VOLATILE )
    return 1;
  if ( first_token != TOKEN_IDENTIFIER )
    return 0;
  while ( 1 )
  {
    suffix_token = next_token();
    if ( suffix_token != TOKEN_SCOPE )
      break;
    qualified_token = next_token();
    if ( qualified_token == TOKEN_STAR )
      return 1;
    if ( qualified_token != TOKEN_IDENTIFIER )
      return 0;
  }
  while ( 1 )
  {
    if ( suffix_token != TOKEN_LEFT_PAREN && suffix_token != TOKEN_LEFT_BRACKET )
    {
      if ( suffix_token != TOKEN_RIGHT_PAREN )
        break;
      if ( !open_parentheses-- )
        break;
    }
    if ( suffix_token == TOKEN_LEFT_PAREN )
      return 1;
    if ( suffix_token == TOKEN_LEFT_BRACKET )
    {
      bracket_kind = cxx_scan_declarator_brackets();
      if ( !bracket_kind )
        return 0;
      if ( bracket_kind < 0 )
        return 1;
    }
    suffix_token = next_token();
  }
  switch ( suffix_token )
  {
    case TOKEN_ASSIGN:
    case TOKEN_SEMICOLON:
    case TOKEN_KEYWORD_CONST:
    case TOKEN_KEYWORD_VOLATILE:
      result = 1;
      break;
    case TOKEN_COMMA:
      result = cxx_scan_declarator_tokens(0);
      break;
    default:
      result = 0;
      break;
  }
  return result;
}
