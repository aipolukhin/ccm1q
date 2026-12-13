#include "compiler_abi.h"
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *, int);
extern char float_operand_text;
extern char *__cdecl hex_digits(unsigned int, int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char float_operand_digits[23];
char *__cdecl ccm_float_operand_text(unsigned int *constant_words, int constant_class);

char *__cdecl ccm_float_operand_text(unsigned int *constant_words, int constant_class)
{
  char *high_digits;
  char *low_digits;
  unsigned int operand_high;
  unsigned int operand_low;
  unsigned int narrowed_word;
  char *digits_end;

  if ( constant_class == 29 )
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
