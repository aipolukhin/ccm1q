#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern unsigned int __cdecl copy_token_text(unsigned int *, unsigned char *, int);
extern unsigned int __cdecl push_back_token(unsigned int *);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
extern unsigned int __cdecl push_stack_mode(unsigned char *);
extern int pop_stack_mode(void);
extern short expect_pragma_close();
short parse_pragma_function();

short parse_pragma_function()
{
  unsigned char mode_name[256];
  int token_code;
  unsigned int token[14];

  mode_name[0] = 0;
  CCM1Q_LOW_U16(token_code) = expect_pragma_open();
  if ( (unsigned short)token_code )
    return token_code;
  CCM1Q_LOW_U16(token_code) = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( (unsigned short)token_code == TOKEN_IDENTIFIER )
  {
    copy_token_text(token, mode_name, 256);
    ccm_scan_token(token, SCANNER_DIRECTIVE);
  }
  push_back_token(token);
  if ( mode_name[0] )
  {
    if ( !push_stack_mode(mode_name) )
      ccm_raw_template_message(str_invalid_pragma_argument);
  }
  else if ( !pop_stack_mode() )
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
