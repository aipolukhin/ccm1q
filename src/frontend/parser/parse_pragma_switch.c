#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "scanner_tokens.h"
#include "switch_strategy.h"

short expect_pragma_open(void);
unsigned int copy_token_text(unsigned int *, unsigned char *, int);
extern char str_invalid_pragma_argument[];
extern char str_invalid_pragma_delimeter[];
short expect_pragma_close(void);
short parse_pragma_switch(void)
{
  unsigned char scope_word[256];
  short token_code;
  SdsTokenBuffer token;
  unsigned char setting_word[256];

  token_code = expect_pragma_open();
  if ( token_code )
    return token_code;
  token_code = ccm_scan_token(&token.token, SCANNER_DIRECTIVE);
  if ( token_code == TOKEN_IDENTIFIER )
  {
    copy_token_text(token.words, scope_word, 256);
    token_code = ccm_scan_token(&token.token, SCANNER_DIRECTIVE);
    if ( token_code == TOKEN_COMMA )
    {
      token_code = ccm_scan_token(&token.token, SCANNER_DIRECTIVE);
      if ( token_code == TOKEN_IDENTIFIER )
      {
        copy_token_text(token.words, setting_word, 256);
        if ( !apply_switch_pragma((const char *)scope_word, (const char *)setting_word) )
          ccm_raw_template_message(str_invalid_pragma_argument);
      }
      else
      {
        ccm_raw_template_message(str_invalid_pragma_argument);
      }
    }
    else
    {
      ccm_raw_template_message(str_invalid_pragma_delimeter);
    }
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
