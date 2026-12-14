#include "compiler_abi.h"
#include "scanner_character_classes.h"
#include "scanner_token_source.h"

int source_getc(void);
int src_push(int character);
extern char identifier_extra_char;

short scan_number_token(int first_character)
{
  int after_exponent = 0;
  int character;

  append_token_text_byte(first_character);
  while (1) {
    character = source_getc();
    if (!scanner_character_matches(character, SCANNER_CLASS_ALNUM) &&
        character != '_' && character != (unsigned char)identifier_extra_char &&
        character != '.' && !(after_exponent && (character == '+' || character == '-')))
      break;
    append_token_text_byte(character);
    after_exponent = character == 'E' || character == 'e';
  }
  src_push(character);
  finish_token_text(TOKEN_NUMBER_TEXT);
  return TOKEN_NUMBER_TEXT;
}
