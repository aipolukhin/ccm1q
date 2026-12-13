/* Consumes consecutive access specifiers, applies the public, protected or private flag, and diagnoses a missing colon. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
extern int peek_token();
extern int next_token();
extern int unget_token();
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_missing_colon_after_access_spec[];
int __cdecl cxx_member_access_specifier(int *current_access);

int __cdecl cxx_member_access_specifier(int *current_access)
{
  int next_token_code;
  int access_token;

  while ( 1 )
  {
    next_token_code = peek_token();
    access_token = next_token_code;
    if ( next_token_code != TOKEN_KEYWORD_PUBLIC && next_token_code != TOKEN_KEYWORD_PROTECTED && next_token_code != TOKEN_KEYWORD_PRIVATE )
      break;
    next_token();
    if ( access_token == 121 )
    {
      *current_access = 0;
    }
    else if ( access_token == 120 )
    {
      *current_access = 4096;
    }
    else
    {
      *current_access = 2048;
    }
    if ( next_token() != TOKEN_COLON )
    {
      unget_token();
      ccm_raw_template_message(str_missing_colon_after_access_spec);
    }
  }
  return next_token_code;
}
