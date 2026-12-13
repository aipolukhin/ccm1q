#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_tokens.h"

short ccm_scan_token(unsigned int *, int);
int ccm_raw_template_message(char *source);
extern char str_filename_too_long[];
int copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern char str_invalid_line_directive[];
int set_source_line(int);
char *lib_strcpy(char *destination, const char *source);
extern char source_file_name[1032];
extern char presumed_file_name;
extern char presumed_name_known;
extern char names_to_save;

void line_directive(void)
{
  char file_name[1028];
  SdsTokenBuffer input;
  int has_name = 0;

  short code = ccm_scan_token(input.words, SCANNER_DIRECTIVE);
  if ( code != TOKEN_NUMBER_TEXT )
    goto invalid_line_directive;
  int line_number = token_decimal_value(&input.token, 0x0fffffffu);
  if ( !line_number )
    goto invalid_line_directive;

  code = ccm_scan_token(input.words, SCANNER_DIRECTIVE);
  if ( code != TOKEN_LINE_BREAK )
  {
    if ( code != TOKEN_STRING_LITERAL || input.token.text[0] != '"' )
      goto invalid_line_directive;
    if ( !copy_string_token(&input.token, file_name, 1026) )
    {
      ccm_raw_template_message(str_filename_too_long);
      goto skip_to_line_break;
    }
    has_name = 1;
    code = ccm_scan_token(input.words, SCANNER_DIRECTIVE);
    if ( code != TOKEN_LINE_BREAK )
      goto invalid_line_directive;
  }

  set_source_line(line_number);
  if ( has_name )
  {
    lib_strcpy(presumed_name_known ? source_file_name : &presumed_file_name, file_name);
    names_to_save = 1;
  }
  return;

invalid_line_directive:
  ccm_raw_template_message(str_invalid_line_directive);
skip_to_line_break:
  while ( code != TOKEN_LINE_BREAK )
    code = ccm_scan_token(input.words, SCANNER_DIRECTIVE);
}
