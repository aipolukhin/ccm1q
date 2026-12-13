#include "compiler_abi.h"
#include "scanner_keywords.h"
extern int scanned_token;
extern int spare_token;
extern char position_saved;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char saved_presumed_name[1026];
extern char presumed_file_name;
extern char saved_source_file_name[1040];
extern char source_file_name[1032];
extern char names_to_save;
extern int diagnostic_position_alternate;
extern int diagnostic_position;
extern char saved_name_known;
extern char presumed_name_known;
extern short __cdecl ccm_scan_token(unsigned int *, int);
extern int ccm_process_pragma();
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_line[];
extern char *line_directive();
extern char str_pragma[];
extern unsigned int __cdecl token_message_text(int);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_invalid_directive[];
short get_token();

short get_token()
{
  short first_code;
  short directive_code;
  int directive_name;
  int previous_token;
  short keyword_code;
  short token_code;
  short directive_kind;

  previous_token = scanned_token;
  scanned_token = spare_token;
  spare_token = previous_token;
  if ( position_saved )
  {
    position_saved = 0;
    return *(unsigned short *)scanned_token;
  }
  if ( names_to_save )
  {
    lib_strcpy(saved_presumed_name, &presumed_file_name);
    lib_strcpy(saved_source_file_name, source_file_name);
    names_to_save = 0;
  }
  diagnostic_position_alternate = diagnostic_position;
  saved_name_known = presumed_name_known;
  while ( 1 )
  {
    first_code = ccm_scan_token((unsigned int *)scanned_token, SCANNER_SOURCE);
    token_code = first_code;
    if ( first_code != TOKEN_HASH || (*(unsigned short *)(scanned_token + 8) & 1) == 0 )
      break;
    directive_code = ccm_scan_token((unsigned int *)scanned_token, SCANNER_DIRECTIVE);
    directive_kind = directive_code;
    if ( directive_code != TOKEN_LINE_BREAK )
    {
      if ( directive_code == TOKEN_IDENTIFIER )
      {
        if ( !lib_strcmp((const char *)(scanned_token + 16), str_pragma) )
        {
          ccm_process_pragma();
        }
        else
        {
          if ( lib_strcmp((const char *)(scanned_token + 16), ccm1q_ref_text_line) )
            goto invalid_directive;
          line_directive();
        }
      }
      else
      {
invalid_directive:
        directive_name = token_message_text(scanned_token);
        report_error_with_text(str_invalid_directive, directive_name);
        while ( directive_kind != TOKEN_LINE_BREAK )
          directive_kind = ccm_scan_token((unsigned int *)scanned_token, SCANNER_DIRECTIVE);
      }
    }
  }
  if ( first_code == TOKEN_IDENTIFIER && *(unsigned short *)(scanned_token + 2) <= 9u )
  {
    keyword_code = find_hashed_name((char *)(scanned_token + 16));
    if ( keyword_code )
    {
      token_code = keyword_code;
      *(unsigned short *)scanned_token = keyword_code;
    }
  }
  return token_code;
}
