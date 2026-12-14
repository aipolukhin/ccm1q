#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"
#include "driver_source.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"

extern char str_invalid_pragma_srcpath[];
int copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
short pragma_srcpath(void)
{
  short result;
  short path_code;
  SdsTokenBuffer path_token;

  path_code = ccm_scan_token(&path_token.token, SCANNER_DIRECTIVE);
  if ( path_code != TOKEN_STRING_LITERAL
    || path_token.token.text[0] != '"'
    || !copy_string_token(&path_token.token, srcpath_directory, 1026)
    || (result = ccm_scan_token(&path_token.token, SCANNER_DIRECTIVE), path_code = result, result != TOKEN_LINE_BREAK) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcpath);
    return path_code;
  }
  return result;
}
