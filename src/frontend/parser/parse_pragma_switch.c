#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern unsigned int __cdecl copy_token_text(unsigned int *, unsigned char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
extern unsigned int __cdecl apply_switch_pragma(unsigned char *, unsigned char *);
extern char str_invalid_pragma_delimeter[];
extern short expect_pragma_close();
short parse_pragma_switch();

short parse_pragma_switch()
{
  unsigned char scope_word[256];
  int token_code;
  unsigned int token[14];
  unsigned char setting_word[256];

  CCM1Q_LOW_U16(token_code) = expect_pragma_open();
  if ( (unsigned short)token_code )
    return token_code;
  CCM1Q_LOW_U16(token_code) = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( (unsigned short)token_code == TOKEN_IDENTIFIER )
  {
    copy_token_text(token, scope_word, 256);
    CCM1Q_LOW_U16(token_code) = ccm_scan_token(token, SCANNER_DIRECTIVE);
    if ( (unsigned short)token_code == TOKEN_COMMA )
    {
      CCM1Q_LOW_U16(token_code) = ccm_scan_token(token, SCANNER_DIRECTIVE);
      if ( (unsigned short)token_code == TOKEN_IDENTIFIER )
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
