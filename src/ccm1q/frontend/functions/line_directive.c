#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
extern unsigned int __cdecl ccm_scan_token(unsigned char *, int);
extern unsigned int __cdecl token_decimal_value(unsigned char *, int);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_filename_too_long[];
extern int __cdecl copy_string_token(SdsScannedTokenText *token, char *output, int capacity);
extern char str_invalid_line_directive[];
extern int __cdecl set_source_line(int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char source_file_name[1032];
extern char presumed_file_name;
extern char presumed_name_known;
extern char names_to_save;
char *line_directive();

char *line_directive()
{
  char *result;
  unsigned char file_name[1028];
  int line_code;
  unsigned char line_token[56];
  char *name_copied;
  int line_number;

  name_copied = 0;
  CCM1Q_LOW_U16(line_code) = ccm_scan_token(line_token, SCANNER_DIRECTIVE);
  if ( (unsigned short)line_code != TOKEN_NUMBER_TEXT )
    goto invalid_line_directive;
  line_number = token_decimal_value(line_token, 0xFFFFFFF);
  if ( !line_number )
    goto invalid_line_directive;
  CCM1Q_LOW_U16(line_code) = ccm_scan_token(line_token, SCANNER_DIRECTIVE);
  if ( (unsigned short)line_code != TOKEN_LINE_BREAK )
  {
    if ( (unsigned short)line_code != TOKEN_STRING_LITERAL || line_token[16] != 34 )
      goto invalid_line_directive;
    if ( !copy_string_token((SdsScannedTokenText *)line_token, (char *)file_name, 1026) )
    {
      ccm_raw_template_message(str_filename_too_long);
      goto skip_to_line_break;
    }
    name_copied = file_name;
    CCM1Q_LOW_U16(line_code) = ccm_scan_token(line_token, SCANNER_DIRECTIVE);
    if ( (unsigned short)line_code != TOKEN_LINE_BREAK )
    {
invalid_line_directive:
      ccm_raw_template_message(str_invalid_line_directive);
skip_to_line_break:
      while ( 1 )
      {
        result = (char *)(unsigned short)line_code;
        if ( (unsigned short)line_code == TOKEN_LINE_BREAK )
          break;
        CCM1Q_LOW_U16(line_code) = ccm_scan_token(line_token, SCANNER_DIRECTIVE);
      }
      return result;
    }
  }
  result = (char *)set_source_line(line_number);
  if ( name_copied )
  {
    result = lib_strcpy(&source_file_name[(&presumed_file_name - source_file_name) & ((presumed_name_known != 0) - 1)], name_copied);
    names_to_save = 1;
  }
  return result;
}
