#include "compiler_abi.h"
#include "scanner_tokens.h"

short expect_pragma_open(void);
short ccm_scan_token(unsigned int *, int);
int push_back_token(const void *);
void set_alignment_floor(int requested_alignment);
char ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
short expect_pragma_close(void);
short pragma_minalign(void)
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
