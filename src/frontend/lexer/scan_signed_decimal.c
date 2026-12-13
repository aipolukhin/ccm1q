#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "scanner_text.h"

short ccm_scan_token(unsigned int *, int);
short scan_signed_decimal(unsigned int *value_word)
{
  short result;
  short token_code;
  int negative;
  SdsTokenBuffer token;

  negative = 0;
  result = ccm_scan_token(token.words, SCANNER_DIRECTIVE);
  token_code = result;
  if ( result != TOKEN_NUMBER_TEXT )
  {
    if ( result == TOKEN_MINUS )
    {
      negative = 1;
    }
    else if ( result != TOKEN_PLUS )
    {
      return result;
    }
    token_code = ccm_scan_token(token.words, SCANNER_DIRECTIVE);
  }
  if ( token_code != TOKEN_NUMBER_TEXT )
    return token_code;
  *value_word = token_decimal_value(&token.token, 0x7FFFFFFF);
  if ( negative )
    *value_word = -*value_word;
  return token_code;
}
