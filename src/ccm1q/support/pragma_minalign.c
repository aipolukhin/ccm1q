#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short expect_pragma_open();
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern int __cdecl push_back_token(const void *);
extern void __cdecl set_alignment_floor(int requested_alignment);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
extern short expect_pragma_close();
short pragma_minalign();

short pragma_minalign()
{
  short token_code;
  short open_code;
  unsigned int token[14];

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  token_code = ccm_scan_token(token, SCANNER_DIRECTIVE);
  if ( token_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(token);
    set_alignment_floor(0);
  }
  else if ( token_code == TOKEN_NUMBER_TEXT && !CCM1Q_BYTE_1(token[4]) && (CCM1Q_LOW_CHAR(token[4]) == 49 || CCM1Q_LOW_CHAR(token[4]) == 50 || CCM1Q_LOW_CHAR(token[4]) == 52) )
  {
    set_alignment_floor(CCM1Q_LOW_CHAR(token[4]) - 48);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
