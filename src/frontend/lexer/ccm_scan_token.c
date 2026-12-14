/* Read the next token, leaving the first character of its successor unread. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "scanner_character_classes.h"
#include "scanner_token_source.h"

int source_getc(void);
int source_char_line(void);
int src_push(int character);
int line_comments_allowed(void);
int dialect_option(void);

extern int token_pushed_back;
extern int previous_token_line;
extern int current_token_line;
extern int diagnostic_position;
extern int newline_seen;
extern char identifier_extra_char;
extern char scanning_header_name;
extern char str_illegal_newline_in_header_file_n[];

static int identifier_extension(int character)
{
  return character == '_' || character == (unsigned char)identifier_extra_char;
}

static int follows_identifier(int character)
{
  return scanner_character_matches(character, SCANNER_CLASS_ALNUM) ||
         identifier_extension(character);
}

static int starts_number(int character)
{
  if (character == '.') {
    int next = source_getc();
    src_push(next);
    if (scanner_character_matches(next, SCANNER_CLASS_DIGIT))
      return 1;
  }
  return scanner_character_matches(character, SCANNER_CLASS_DIGIT);
}

/* The comment readers start after the opening delimiter. */
static int whitespace_start(int character)
{
  int next;

  if (scanner_character_matches(character, SCANNER_CLASS_SPACE))
    return character;
  if (character != '/')
    return 0;
  next = source_getc();
  if (next == '*')
    return SCANNER_BLOCK_COMMENT;
  if (line_comments_allowed() && next == '/')
    return SCANNER_LINE_COMMENT;
  src_push(next);
  return 0;
}

static short scan_identifier(int character)
{
  do {
    append_token_text_byte(character);
    character = source_getc();
  } while (follows_identifier(character));
  src_push(character);
  finish_token_text(TOKEN_IDENTIFIER);
  return TOKEN_IDENTIFIER;
}

static short scan_header_name(int character)
{
  int closer = character == '"' ? '"' : '>';

  append_token_text_byte(character);
  for (;;) {
    character = source_getc();
    if (character == closer)
      break;
    if (character == '\n') {
      ccm_raw_template_message(str_illegal_newline_in_header_file_n);
      src_push(character);
      break;
    }
    append_token_text_byte(character);
  }
  append_token_text_byte(closer);
  finish_token_text(TOKEN_HEADER_NAME);
  return TOKEN_HEADER_NAME;
}

static short assignment_suffix(short code, int next)
{
  if (next == '=') {
    append_token_text_byte(next);
    return code + TOKEN_EQUAL_SUFFIX_DELTA;
  }
  src_push(next);
  return code;
}

static short repeated_operator(short code, int character, int next)
{
  if (next == character) {
    append_token_text_byte(next);
    return code + TOKEN_REPEATED_OPERATOR_DELTA;
  }
  return assignment_suffix(code, next);
}

static int take_character(int expected)
{
  int next = source_getc();

  if (next == expected) {
    append_token_text_byte(next);
    return 1;
  }
  src_push(next);
  return 0;
}

static short scan_dot_suffix(void)
{
  int next = source_getc();

  if (next == '*' && dialect_option()) {
    append_token_text_byte(next);
    return TOKEN_DOT_STAR;
  }
  if (next == '.') {
    int third = source_getc();

    if (third == '.') {
      append_token_text_byte('.');
      append_token_text_byte('.');
      return TOKEN_ELLIPSIS;
    }
    src_push(third);
  }
  src_push(next);
  return TOKEN_DOT;
}

static short scan_punctuation(int character)
{
  int next;
  short code;

  append_token_text_byte(character);
  switch (character) {
    case '!': return assignment_suffix(TOKEN_EXCLAMATION, source_getc());
    case '#': return take_character('#') ? TOKEN_DOUBLE_HASH : TOKEN_HASH;
    case '%': return assignment_suffix(TOKEN_PERCENT, source_getc());
    case '&': return repeated_operator(TOKEN_AMPERSAND, character, source_getc());
    case '(': return TOKEN_LEFT_PAREN;
    case ')': return TOKEN_RIGHT_PAREN;
    case '*': return assignment_suffix(TOKEN_STAR, source_getc());
    case '+': return repeated_operator(TOKEN_PLUS, character, source_getc());
    case ',': return TOKEN_COMMA;
    case '-':
      next = source_getc();
      if (next != '>')
        return repeated_operator(TOKEN_MINUS, character, next);
      append_token_text_byte('>');
      return dialect_option() && take_character('*') ? TOKEN_ARROW_STAR : TOKEN_ARROW;
    case '.': return scan_dot_suffix();
    case '/': return assignment_suffix(TOKEN_SLASH, source_getc());
    case ':': return dialect_option() && take_character(':') ? TOKEN_SCOPE : TOKEN_COLON;
    case ';': return TOKEN_SEMICOLON;
    case '<':
    case '>':
      code = character == '<' ? TOKEN_LESS : TOKEN_GREATER;
      next = source_getc();
      if (next == character) {
        append_token_text_byte(next);
        code += TOKEN_REPEATED_OPERATOR_DELTA;
        next = source_getc();
      }
      return assignment_suffix(code, next);
    case '=': return assignment_suffix(TOKEN_ASSIGN, source_getc());
    case '?': return TOKEN_QUESTION;
    case '[': return TOKEN_LEFT_BRACKET;
    case ']': return TOKEN_RIGHT_BRACKET;
    case '^': return assignment_suffix(TOKEN_CARET, source_getc());
    case '{': return TOKEN_LEFT_BRACE;
    case '|': return repeated_operator(TOKEN_PIPE, character, source_getc());
    case '}': return TOKEN_RIGHT_BRACE;
    case '~': return TOKEN_TILDE;
    default: return TOKEN_INVALID_CHARACTER;
  }
}

short ccm_scan_token(SdsScannedTokenText *token, enum ScannerMode mode)
{
  if (token_pushed_back) {
    short code;

    ccm_copy_bytes_forward(token, pushed_back_token, SCANNER_TOKEN_BYTES);
    token_pushed_back = 0;
    code = token->code;
    if (!(code == TOKEN_SPACE && (mode == SCANNER_SOURCE || mode == SCANNER_DIRECTIVE)) &&
        !(code == TOKEN_LINE_BREAK && mode == SCANNER_SOURCE)) {
      diagnostic_position = token->position;
      return code;
    }
  }

  for (;;) {
    int character = source_getc();
    int whitespace;
    int quote;
    int wide = 0;
    short code;

    start_token(token, source_char_line());
    previous_token_line = current_token_line;
    current_token_line = token->position;
    diagnostic_position = token->position;
    if (character == -1) {
      finish_token_text(TOKEN_END_OF_FILE);
      return TOKEN_END_OF_FILE;
    }

    whitespace = whitespace_start(character);
    if (whitespace) {
      if (mode == SCANNER_COPY_TEXT) {
        copy_white_and_comments(whitespace);
      } else {
        code = skip_white_and_comments(whitespace, mode != SCANNER_SOURCE);
        if (mode == SCANNER_WHITESPACE ||
            (mode == SCANNER_DIRECTIVE && code == TOKEN_LINE_BREAK))
          return code;
      }
      continue;
    }

    newline_seen = 0;
    quote = character;
    if (character == 'L') {
      int next = source_getc();

      if (next == '"' || next == '\'') {
        quote = next;
        wide = 1;
      } else {
        src_push(next);
      }
    }

    if (!wide) {
      if (scanner_character_matches(character, SCANNER_CLASS_ALPHA) ||
          identifier_extension(character))
        return scan_identifier(character);
      if (starts_number(character)) {
        if (mode != SCANNER_COPY_TEXT)
          return scan_number_token(character);
        copy_number_text(token, character);
        continue;
      }

      if (scanning_header_name && (character == '"' || character == '<'))
        return scan_header_name(character);
    }

    if (quote == '"' || quote == '\'') {
      if (mode != SCANNER_COPY_TEXT) {
        scan_quoted_literal(quote, wide);
        finish_token_text(quote == '"' ? TOKEN_STRING_LITERAL : TOKEN_CHARACTER_LITERAL);
        return token->code;
      }
      copy_quoted_literal(token, quote, wide);
      continue;
    }

    code = scan_punctuation(character);
    finish_token_text(code);
    if (mode != SCANNER_COPY_TEXT || code == TOKEN_HASH)
      return code;
    out_token(token);
  }
}
