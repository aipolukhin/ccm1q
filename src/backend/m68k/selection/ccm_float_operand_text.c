#include "compiler_abi.h"
#include "instruction_rules.h"

unsigned int ccm_narrow_float_encoding(unsigned int *, int);
extern char float_operand_text;
char *hex_digits(unsigned int, int);
char *lib_strcpy(char *Destination, const char *Source);
extern char float_operand_digits[23];
char *ccm_float_operand_text(unsigned int *constant_words, int constant_class)
{
  char *high_digits;
  char *low_digits;
  unsigned int operand_high;
  unsigned int operand_low;
  unsigned int narrowed_word;
  char *digits_end;

  if ( constant_class == M68K_CONST_FLOAT_ANY_WIDE )
  {
    operand_high = *constant_words;
    operand_low = constant_words[1];
  }
  else
  {
    ccm_narrow_float_encoding(&narrowed_word, (int)constant_words);
    operand_high = narrowed_word;
    operand_low = 0;
  }
  float_operand_text = 58;
  high_digits = hex_digits(operand_high, 8);
  lib_strcpy(float_operand_digits, high_digits);
  low_digits = hex_digits(operand_low, 8);
  lib_strcpy(&float_operand_digits[8], low_digits);
  for ( digits_end = &float_operand_digits[15]; *digits_end == 48; --digits_end )
    ;
  if ( *digits_end == 58 )
    ++digits_end;
  digits_end[1] = 0;
  return &float_operand_text;
}
