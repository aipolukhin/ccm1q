/* Uses the declarator lookahead and token replay state to recognize a parenthesized type, with the original nesting counter transitions. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *);
extern int next_token(void);
extern int __cdecl cxx_read_type_start(int *);
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *);
int __cdecl cxx_is_type_after_paren(void);

int __cdecl cxx_is_type_after_paren(void)
{
  SdsDeclaratorLookahead saved;
  int looks_like_type = 0;
  cxx_begin_declarator_lookahead(&saved);
  if ( next_token() == TOKEN_LEFT_PAREN )
  {
    int token = next_token();
    if ( token == TOKEN_AMPERSAND || token == TOKEN_STAR )
      looks_like_type = 1;
    else if ( token == TOKEN_IDENTIFIER )
    {
      if ( cxx_read_type_start(&token) && (token = next_token(), token != TOKEN_LEFT_BRACKET) )
      {
        if ( token == TOKEN_LEFT_PAREN )
        {
          int depth = 1;
          while ( 1 )
          {
            token = next_token();
            if ( token == TOKEN_END_OF_FILE )
              break;
             
            if ( token == TOKEN_RIGHT_PAREN && !--depth )
              break;
            if ( token == TOKEN_LEFT_PAREN )
              ++depth;
            else if ( token == TOKEN_RIGHT_PAREN )
              --depth;
          }
          if ( token != TOKEN_END_OF_FILE )
          {
            token = next_token();
            looks_like_type = token == TOKEN_RIGHT_PAREN || token == TOKEN_LEFT_PAREN || token == TOKEN_LEFT_BRACKET;
          }
        }
      }
      else
        looks_like_type = 1;
    }
  }
  cxx_restore_declarator_lookahead(&saved);
  return looks_like_type;
}
