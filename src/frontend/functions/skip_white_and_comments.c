#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_tokens.h"
extern int source_getc();
extern int line_comments_allowed();
extern int __cdecl src_push(int);
extern int lib_mb_cur_max;
extern char *lib_pctype;
extern int __cdecl lib_isctype(int C, int Type);
extern int diagnostic_position;
extern int source_char_line();
extern int __cdecl ccm_pragma_warning(char *Source);
extern const char nested_comment_warning;
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_comment_not_terminated[];
extern int newline_seen;
short __cdecl skip_white_and_comments(int unused, int first_char, int stop_at_newline);

short __cdecl skip_white_and_comments(int unused, int first_char, int stop_at_newline)
{
  int state;
  int lookahead;
  int saw_newline;
  unsigned int next_char;

  saw_newline = 0;
  state = 0;
  if ( first_char == 10 )
  {
    saw_newline = 1;
    if ( stop_at_newline )
      goto return_whitespace_token;
  }
  if ( first_char == 99 )
    state = 1;
  if ( first_char == 67 )
    state = 4;
  while ( 2 )
  {
    next_char = source_getc();
    switch ( state )
    {
      case 0:
        if ( next_char != 10 || (saw_newline = 1, !stop_at_newline) )
        {
          if ( next_char == 47 )
          {
            lookahead = source_getc();
            if ( lookahead == 42 )
            {
              state = 1;
              continue;
            }
            if ( lookahead == 47 && line_comments_allowed() )
            {
              state = 4;
              continue;
            }
            src_push(lookahead);
          }
          if ( next_char < 0x80 )
          {
            if ( lib_mb_cur_max <= 1 ? *((unsigned short *)lib_pctype + next_char) & 8 : lib_isctype(next_char, 8) )
              continue;
          }
          goto put_back_delimiter;
        }
        goto return_whitespace_token;
      case 1:
        switch ( next_char )
        {
          case 0xFFFFFFFF:
            goto unterminated_comment;
          case 0x2Fu:
            state = 2;
            break;
          case 0x2Au:
            state = 3;
            break;
        }
        continue;
      case 2:
        if ( next_char == -1 )
          goto unterminated_comment;
        if ( next_char == 42 )
        {
          diagnostic_position = source_char_line();
          ccm_pragma_warning((char *)&nested_comment_warning);
          state = 3;
        }
        else if ( next_char != 47 )
        {
          state = 1;
        }
        continue;
      case 3:
        if ( next_char != -1 )
        {
          if ( next_char == 47 )
          {
            state = 0;
          }
          else if ( next_char != 42 )
          {
            state = 1;
          }
          continue;
        }
unterminated_comment:
        diagnostic_position = source_char_line();
        ccm_raw_template_message(str_comment_not_terminated);
put_back_delimiter:
        src_push(next_char);
return_whitespace_token:
        if ( saw_newline )
        {
          append_token_text_byte('\n');
          newline_seen = 1;
          finish_token_text(TOKEN_LINE_BREAK);
          return TOKEN_LINE_BREAK;
        }
        else
        {
          append_token_text_byte(' ');
          finish_token_text(TOKEN_SPACE);
          return TOKEN_SPACE;
        }
      case 4:
        if ( next_char == -1 )
          goto put_back_delimiter;
        if ( next_char != 10 )
          continue;
        saw_newline = 1;
        if ( stop_at_newline )
          goto return_whitespace_token;
        state = 0;
        continue;
    }
  }
}
