#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_tokens.h"

int source_getc(void);
extern char identifier_extra_char;
extern int ctype_maximum_bytes;
extern char *native_ctype_table;
int lib_isctype(int C, int Type);
int src_push(int);
short scan_number_token(int unused, char first_char)
{
  int class_bits;
  int after_exponent;
  unsigned int next_char;

  after_exponent = 0;
  append_token_text_byte(first_char);
  while ( 1 )
  {
    next_char = source_getc();
    if ( next_char >= 0x80 || (ctype_maximum_bytes <= 1 ? (class_bits = *((unsigned short *)native_ctype_table + next_char) & 0x107) : (class_bits = lib_isctype(next_char, 263)), !class_bits) )
    {
      if ( next_char != 95 && (unsigned char)identifier_extra_char != next_char && next_char != 46 && (!after_exponent || next_char != 43 && next_char != 45) )
        break;
    }
    append_token_text_byte(next_char);
    after_exponent = next_char == 69 || next_char == 101;
  }
  src_push(next_char);
  finish_token_text(TOKEN_NUMBER_TEXT);
  return TOKEN_NUMBER_TEXT;
}
