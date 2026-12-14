#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "scanner_text.h"

short expect_pragma_open(void);
short ccm_scan_token(unsigned int *, int);
unsigned int push_back_token(unsigned int *);
void set_alignment_ceiling(int requested_alignment);
int ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_argument[];
short expect_pragma_close(void);
short pragma_maxalign(void)
{
  short argument_code;
  short open_code;
  SdsTokenBuffer argument;

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(argument.words, SCANNER_DIRECTIVE);
  if ( argument_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(argument.words);
    set_alignment_ceiling(0);
  }
  else if ( argument_code == TOKEN_NUMBER_TEXT && !argument.token.text[1] &&
            (argument.token.text[0] == '1' || argument.token.text[0] == '2' || argument.token.text[0] == '4') )
  {
    set_alignment_ceiling(argument.token.text[0] - '0');
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
