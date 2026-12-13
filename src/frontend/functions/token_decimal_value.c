#include "compiler_abi.h"
#include "scanner_text.h"

extern int ctype_maximum_bytes;
extern char *native_ctype_table;
int lib_isctype(int character, int mask);

enum { CTYPE_DECIMAL_DIGIT = 4 };
extern char ccm_digit_values[256];
unsigned int token_decimal_value(const SdsScannedTokenText *token, unsigned int limit)
{
  int digit;
  const SdsTokenTextFragment *continuation;
  const unsigned char *text;
  unsigned int value;

  text = (const unsigned char *)token->text;
  value = 0;
  continuation = token->suffix;
  while ( 1 )
  {
    if ( !*text && !continuation )
      return value;
    if ( !*text )
    {
      text = (const unsigned char *)continuation->text;
      continuation = continuation->next;
    }
    if ( *text >= 0x80u )
      break;
    if ( !(ctype_maximum_bytes <= 1 ? ((unsigned short *)native_ctype_table)[*text] & CTYPE_DECIMAL_DIGIT : lib_isctype(*text, CTYPE_DECIMAL_DIGIT)) )
      break;
    digit = (unsigned char)ccm_digit_values[*text];
    value = digit + 10 * value;
    if ( value > limit )
      break;
    ++text;
  }
  return 0;
}
