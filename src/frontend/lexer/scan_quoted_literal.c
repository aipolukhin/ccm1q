#include "compiler_abi.h"
#include "scanner_text.h"
extern int source_getc();
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_illegal_newline_in_character_or_s[];
extern char suppress_quoted_newline_diagnostic;
extern int __cdecl src_push(int);
extern char str_empty_character_literal[];
int __cdecl scan_quoted_literal(int unused, int quote, int wide);

int __cdecl scan_quoted_literal(int unused, int quote, int wide)
{
  int result;
  int next_char;
  int nonempty;

  nonempty = 0;
  if ( wide )
  {
    append_token_text_byte('L');
  }
  append_token_text_byte(quote);
  while ( 1 )
  {
    while ( 1 )
    {
      next_char = source_getc();
      if ( next_char != 92 )
        break;
      next_char = source_getc();
      if ( next_char == 10 )
        break;
      append_token_text_byte(92);
      append_token_text_byte(next_char);
      nonempty = 1;
    }
    append_token_text_byte(next_char);
    if ( next_char == 10 )
    {
      if ( !suppress_quoted_newline_diagnostic )
        ccm_raw_template_message(str_illegal_newline_in_character_or_s);
      src_push(10);
      next_char = quote;
    }
    result = next_char;
    if ( quote == next_char )
      break;
    nonempty = 1;
  }
  if ( quote == 39 && !nonempty )
    return ccm_raw_template_message(str_empty_character_literal);
  return result;
}
