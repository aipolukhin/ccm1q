#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl ccm_scan_token(unsigned char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_pragma_srcpath[];
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern char srcpath_directory;
short pragma_srcpath();

short pragma_srcpath()
{
  short result;
  short path_code;
  unsigned char path_token[56];

  path_code = ccm_scan_token(path_token, SCANNER_DIRECTIVE);
  if ( path_code != TOKEN_STRING_LITERAL
    || path_token[16] != 34
    || !copy_string_token((SdsScannedTokenText *)path_token, &srcpath_directory, 1026)
    || (result = ccm_scan_token(path_token, SCANNER_DIRECTIVE), path_code = result, result != TOKEN_LINE_BREAK) )
  {
    ccm_raw_template_message(str_invalid_pragma_srcpath);
    return path_code;
  }
  return result;
}
