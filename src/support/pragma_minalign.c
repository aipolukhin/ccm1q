#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "scanner_text.h"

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
  SdsTokenBuffer input;

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  token_code = ccm_scan_token(input.words, SCANNER_DIRECTIVE);
  const char *text = input.token.text;
  if ( token_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(input.words);
    set_alignment_floor(0);
  }
  else if ( token_code == TOKEN_NUMBER_TEXT && !text[1] && (text[0] == '1' || text[0] == '2' || text[0] == '4') )
  {
    set_alignment_floor(text[0] - '0');
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
