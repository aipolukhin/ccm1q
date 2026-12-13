#include "compiler_abi.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
short ccm_scan_token(unsigned int *, int);
unsigned int copy_token_text(unsigned int *, unsigned char *, int);
int ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
unsigned int apply_switch_pragma(unsigned char *, unsigned char *);
extern char str_invalid_pragma_delimeter[];
short expect_pragma_close(void);
short parse_pragma_switch(void)
{
  unsigned char scope_word[256];
  short token_code;
  unsigned int token[14];
  unsigned char setting_word[256];

  token_code = expect_pragma_open();
  if ( token_code )
    return token_code;
  token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( token_code == TOKEN_IDENTIFIER )
  {
    copy_token_text(token, scope_word, 256);
    token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
    if ( token_code == TOKEN_COMMA )
    {
      token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
      if ( token_code == TOKEN_IDENTIFIER )
      {
        copy_token_text(token, setting_word, 256);
        if ( !apply_switch_pragma(scope_word, setting_word) )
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
