#include "compiler_abi.h"
#include "scanner_tokens.h"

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
  unsigned int argument[14];

  open_code = expect_pragma_open();
  if ( open_code )
    return open_code;
  argument_code = ccm_scan_token(argument, SCANNER_DIRECTIVE);
  if ( argument_code == TOKEN_RIGHT_PAREN )
  {
    push_back_token(argument);
    set_alignment_ceiling(0);
  }
  else if ( argument_code == TOKEN_NUMBER_TEXT && !((char *)argument)[17] && (((char *)argument)[16] == 49 || ((char *)argument)[16] == 50 || ((char *)argument)[16] == 52) )
  {
    set_alignment_ceiling(((char *)argument)[16] - 48);
  }
  else
  {
    ccm_raw_template_message(str_invalid_pragma_argument);
  }
  return expect_pragma_close();
}
