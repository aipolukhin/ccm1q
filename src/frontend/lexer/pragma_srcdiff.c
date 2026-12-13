#include "compiler_abi.h"
#include "scanner_tokens.h"
extern short __cdecl scan_signed_decimal(unsigned int *);
extern int listing_line_offset;
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_srcdiff[];
extern short __cdecl ccm_scan_token(unsigned int *, int);
short pragma_srcdiff();

short pragma_srcdiff()
{
  short end_code;
  short token_code;
  unsigned int line_end_token[14];

  token_code = scan_signed_decimal((unsigned int *)&listing_line_offset);
  if ( token_code != TOKEN_NUMBER_TEXT || (end_code = ccm_scan_token(line_end_token, SCANNER_DIRECTIVE), token_code = end_code, end_code != TOKEN_LINE_BREAK) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcdiff);
    return token_code;
  }
  return end_code;
}
