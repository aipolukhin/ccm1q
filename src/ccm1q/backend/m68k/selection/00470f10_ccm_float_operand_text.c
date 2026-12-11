/* 00470f10 ccm_float_operand_text (READ: sds_replace $0 on a floating constant (rule aux 28 float, 29 double): ":" and the hexadecimal digits of its words (a float narrowed by ccm_narrow_float_encoding, a double both words), trailing zeros dropped (":0" kept), in float_operand_text (DAT_004b9870). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *, int) __asm__("FUN_00493705");
extern char float_operand_text __asm__("DAT_004b9870");
extern char *__cdecl hex_digits(unsigned int, int) __asm__("FUN_0048f44a");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char float_operand_digits[23] __asm__("DAT_004b9871");
char *__cdecl ccm_float_operand_text(unsigned int *constant_words, int constant_class) __asm__("FUN_00470f10");

char *__cdecl ccm_float_operand_text(unsigned int *constant_words, int constant_class)
{
  char *high_digits; // eax
  char *low_digits; // eax
  unsigned int operand_high; // [esp+Ch] [ebp-10h]
  unsigned int operand_low; // [esp+10h] [ebp-Ch]
  unsigned int narrowed_word; // [esp+14h] [ebp-8h] BYREF
  char *digits_end; // [esp+18h] [ebp-4h]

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
