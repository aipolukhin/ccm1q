/* Scan the next token into its source record. Ordinary and wide literals share the
 * text writers. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "scanner_text.h"

extern char pushed_back_token;
extern int token_pushed_back;
extern int diagnostic_position;
extern int source_getc();
extern int source_char_line();
extern int previous_token_line;
extern int current_token_line;
extern int lib_mb_cur_max;
extern char *lib_pctype;
extern int __cdecl lib_isctype(int C, int Type);
extern int __cdecl copy_white_and_comments(int first_character);
extern short __cdecl skip_white_and_comments(int, int C, int);
extern int line_comments_allowed();
extern int __cdecl src_push(int);
extern int newline_seen;
extern int __cdecl scan_quoted_literal(int, int, int);
extern char __cdecl copy_quoted_literal(const ccm1q_scanner_token_view *token, int delimiter, int wide_literal);
extern char identifier_extra_char;
extern short __cdecl scan_number_token(int, char C);
extern int __cdecl copy_number_text(const ccm1q_scanner_token_view *token, int first_character);
extern char scanning_header_name;
extern int dialect_option();
extern void __cdecl out_token(unsigned int *token);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_illegal_newline_in_header_file_n[];
short __cdecl ccm_scan_token(unsigned int *token, int mode);

short __cdecl ccm_scan_token(unsigned int *token, int mode)
{
  SdsScannedTokenText *record = (SdsScannedTokenText *)token;
  int line;
  int digit_class;
  int letter_class;
  char closer;
  unsigned int ch;
  int colon_next;
  int hash_next;
  int dot_next;
  int dot_third;
  int after_slash;
  int after_l;
  unsigned int after_dot;
  int after_op;
  int after_arrow;
  short saved_code;
  short white_code;
  short token_code;

  if ( token_pushed_back )
  {
    ccm_copy_bytes_forward(token, &pushed_back_token, 0x38u);
    saved_code = record->code;
    token_pushed_back = 0;
    if ( (mode != SCANNER_SOURCE || saved_code != TOKEN_SPACE && saved_code != TOKEN_LINE_BREAK)
      && (mode != SCANNER_DIRECTIVE || saved_code != TOKEN_SPACE) )
    {
      diagnostic_position = record->position;
      return saved_code;
    }
  }
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
start_next_token:
        ch = source_getc();
        line = source_char_line();
        start_token(record, line);
        previous_token_line = current_token_line;
        current_token_line = record->position;
        diagnostic_position = record->position;
        if ( ch == -1 )
        {
          finish_token_text(TOKEN_END_OF_FILE);
          return TOKEN_END_OF_FILE;
        }
        if ( ch >= 0x80 )
          goto check_comment_start;
        if ( !(lib_mb_cur_max <= 1 ? *((unsigned short *)lib_pctype + ch) & 8 : lib_isctype(ch, 8)) )
          goto check_comment_start;
        while ( 1 )
        {
          while ( 1 )
          {
            if ( mode == SCANNER_COPY_TEXT )
            {
              copy_white_and_comments(ch);
              goto start_next_token;
            }
            white_code = skip_white_and_comments((int)token, ch, mode != SCANNER_SOURCE);
            switch ( mode )
            {
              case SCANNER_SOURCE:
                goto start_next_token;
              case SCANNER_DIRECTIVE:
                if ( white_code == TOKEN_LINE_BREAK )
                  return TOKEN_LINE_BREAK;
                goto start_next_token;
              case SCANNER_WHITESPACE:
                return white_code;
            }
check_comment_start:
            if ( ch != 47 )
              goto check_wide_literal;
            after_slash = source_getc();
            if ( after_slash != 42 )
              break;
            ch = 99;
          }
          if ( !line_comments_allowed() || after_slash != 47 )
            break;
          ch = 67;
        }
        src_push(after_slash);
check_wide_literal:
        newline_seen = 0;
        if ( ch != 76 )
          goto scan_token_body;
        after_l = source_getc();
        if ( after_l != 34 && after_l != 39 )
          break;
        if ( mode )
        {
          scan_quoted_literal((int)token, after_l, 1);
          finish_token_text(after_l == '"' ? TOKEN_STRING_LITERAL : TOKEN_CHARACTER_LITERAL);
          return record->code;
        }
        copy_quoted_literal((const ccm1q_scanner_token_view *)token, after_l, 1);
      }
      src_push(after_l);
scan_token_body:
      if ( ch < 0x80 && (lib_mb_cur_max <= 1 ? (letter_class = *((unsigned short *)lib_pctype + ch) & 0x103) : (letter_class = lib_isctype(ch, 259)), letter_class)
        || ch == 95
        || (unsigned char)identifier_extra_char == ch )
      {
        do
        {
          do
          {
            append_token_text_byte(ch);
            ch = source_getc();
            if ( ch >= 0x80 )
              break;
          }
          while ( lib_mb_cur_max <= 1 ? *((unsigned short *)lib_pctype + ch) & 0x107 : lib_isctype(ch, 263) );
        }
        while ( ch == 95 || (unsigned char)identifier_extra_char == ch );
        src_push(ch);
        finish_token_text(TOKEN_IDENTIFIER);
        return TOKEN_IDENTIFIER;
      }
      if ( ch != 46
        || (after_dot = source_getc(), src_push(after_dot), after_dot >= 0x80)
        || (lib_mb_cur_max <= 1 ? (digit_class = *((unsigned short *)lib_pctype + after_dot) & 4) : (digit_class = lib_isctype(after_dot, 4)), !digit_class) )
      {
        if ( ch >= 0x80 )
          break;
        if ( !(lib_mb_cur_max <= 1 ? *((unsigned short *)lib_pctype + ch) & 4 : lib_isctype(ch, 4)) )
          break;
      }
      if ( mode )
        return scan_number_token((int)token, ch);
      copy_number_text((const ccm1q_scanner_token_view *)token, ch);
    }
    if ( scanning_header_name && (ch == 34 || ch == 60) )
      break;
    if ( ch == 34 || ch == 39 )
    {
      if ( mode )
      {
        scan_quoted_literal((int)token, ch, 0);
        finish_token_text(ch == '"' ? TOKEN_STRING_LITERAL : TOKEN_CHARACTER_LITERAL);
        return record->code;
      }
      copy_quoted_literal((const ccm1q_scanner_token_view *)token, ch, 0);
    }
    else
    {
      append_token_text_byte(ch);
      switch ( ch )
      {
        case '!':
          token_code = TOKEN_EXCLAMATION;
          goto read_assignment_suffix;
        case '#':
          hash_next = source_getc();
          if ( hash_next == 35 )
          {
            append_token_text_byte('#');
            token_code = TOKEN_DOUBLE_HASH;
            finish_token_text(TOKEN_DOUBLE_HASH);
          }
          else
          {
            src_push(hash_next);
            token_code = TOKEN_HASH;
            finish_token_text(TOKEN_HASH);
          }
          goto emit_punctuation;
        case '%':
          token_code = TOKEN_PERCENT;
          goto read_assignment_suffix;
        case '&':
          token_code = TOKEN_AMPERSAND;
          goto read_repeated_operator;
        case '(':
          token_code = TOKEN_LEFT_PAREN;
          finish_token_text(TOKEN_LEFT_PAREN);
          goto emit_punctuation;
        case ')':
          token_code = TOKEN_RIGHT_PAREN;
          finish_token_text(TOKEN_RIGHT_PAREN);
          goto emit_punctuation;
        case '*':
          token_code = TOKEN_STAR;
          goto read_assignment_suffix;
        case '+':
          token_code = TOKEN_PLUS;
          goto read_repeated_operator;
        case ',':
          token_code = TOKEN_COMMA;
          finish_token_text(TOKEN_COMMA);
          goto emit_punctuation;
        case '-':
          token_code = TOKEN_MINUS;
          after_op = source_getc();
          if ( after_op != 62 )
            goto check_repeated_operator;
          append_token_text_byte('>');
          if ( dialect_option() )
          {
            after_arrow = source_getc();
            if ( after_arrow == 42 )
            {
              append_token_text_byte('*');
              token_code = TOKEN_ARROW_STAR;
              finish_token_text(TOKEN_ARROW_STAR);
            }
            else
            {
              src_push(after_arrow);
              token_code = TOKEN_ARROW;
              finish_token_text(TOKEN_ARROW);
            }
          }
          else
          {
            token_code = TOKEN_ARROW;
            finish_token_text(TOKEN_ARROW);
          }
          goto emit_punctuation;
        case '.':
          token_code = TOKEN_DOT;
          dot_next = source_getc();
          if ( dot_next == 42 && dialect_option() )
          {
            append_token_text_byte('*');
            token_code = TOKEN_DOT_STAR;
            finish_token_text(TOKEN_DOT_STAR);
            goto emit_punctuation;
          }
          if ( dot_next != 46 )
          {
            src_push(dot_next);
            goto finish_punctuation;
          }
          dot_third = source_getc();
          if ( dot_third != 46 )
          {
            src_push(dot_third);
            src_push(46);
finish_punctuation:
            finish_token_text(token_code);
            goto emit_punctuation;
          }
          append_token_text_byte('.');
          append_token_text_byte('.');
          token_code = TOKEN_ELLIPSIS;
          finish_token_text(TOKEN_ELLIPSIS);
emit_punctuation:
          if ( mode || token_code == TOKEN_HASH )
            return token_code;
          out_token(token);
          break;
        case '/':
          token_code = TOKEN_SLASH;
          goto read_assignment_suffix;
        case ':':
          if ( dialect_option() )
          {
            colon_next = source_getc();
            if ( colon_next == 58 )
            {
              append_token_text_byte(':');
              token_code = TOKEN_SCOPE;
              finish_token_text(TOKEN_SCOPE);
            }
            else
            {
              src_push(colon_next);
              token_code = TOKEN_COLON;
              finish_token_text(TOKEN_COLON);
            }
          }
          else
          {
            token_code = TOKEN_COLON;
            finish_token_text(TOKEN_COLON);
          }
          goto emit_punctuation;
        case ';':
          token_code = TOKEN_SEMICOLON;
          finish_token_text(TOKEN_SEMICOLON);
          goto emit_punctuation;
        case '<':
          token_code = TOKEN_LESS;
          goto scan_shift_suffix;
        case '=':
          token_code = TOKEN_ASSIGN;
          goto read_assignment_suffix;
        case '>':
          token_code = TOKEN_GREATER;
scan_shift_suffix:
          after_op = source_getc();
          if ( after_op != ch )
            goto check_assignment_suffix;
          append_token_text_byte(ch);
          token_code += TOKEN_REPEATED_OPERATOR_DELTA;
read_assignment_suffix:
          after_op = source_getc();
check_assignment_suffix:
          if ( after_op == 61 )
          {
            append_token_text_byte('=');
            token_code += TOKEN_EQUAL_SUFFIX_DELTA;
          }
          else
          {
            src_push(after_op);
          }
          goto finish_punctuation;
        case '?':
          token_code = TOKEN_QUESTION;
          finish_token_text(TOKEN_QUESTION);
          goto emit_punctuation;
        case '[':
          token_code = TOKEN_LEFT_BRACKET;
          finish_token_text(TOKEN_LEFT_BRACKET);
          goto emit_punctuation;
        case ']':
          token_code = TOKEN_RIGHT_BRACKET;
          finish_token_text(TOKEN_RIGHT_BRACKET);
          goto emit_punctuation;
        case '^':
          token_code = TOKEN_CARET;
          goto read_assignment_suffix;
        case '{':
          token_code = TOKEN_LEFT_BRACE;
          finish_token_text(TOKEN_LEFT_BRACE);
          goto emit_punctuation;
        case '|':
          token_code = TOKEN_PIPE;
read_repeated_operator:
          after_op = source_getc();
check_repeated_operator:
          if ( after_op != ch )
            goto check_assignment_suffix;
          append_token_text_byte(after_op);
          token_code += TOKEN_REPEATED_OPERATOR_DELTA;
          goto finish_punctuation;
        case '}':
          token_code = TOKEN_RIGHT_BRACE;
          finish_token_text(TOKEN_RIGHT_BRACE);
          goto emit_punctuation;
        case '~':
          token_code = TOKEN_TILDE;
          finish_token_text(TOKEN_TILDE);
          goto emit_punctuation;
        default:
          token_code = TOKEN_INVALID_CHARACTER;
          finish_token_text(TOKEN_INVALID_CHARACTER);
          goto emit_punctuation;
      }
    }
  }
  if ( ch == '"' )
    closer = '"';
  else
    closer = '>';
  ++current_token->text_length;
  if ( !--token_text_room )
    goto spill_header_character;
  *token_text_cursor++ = ch;
  while ( 1 )
  {
    ch = source_getc();
    if ( closer == ch )
      break;
    if ( ch == 10 )
    {
      ccm_raw_template_message(str_illegal_newline_in_header_file_n);
      src_push(10);
      break;
    }
    ++current_token->text_length;
    if ( --token_text_room )
      *token_text_cursor++ = ch;
    else
spill_header_character:
      spill_token_text(ch);
  }
  append_token_text_byte(closer);
  finish_token_text(TOKEN_HEADER_NAME);
  return TOKEN_HEADER_NAME;
}
