/* Inverse of ccm_float_operand_text (00470f10), from its code: the constant's two words as
   they are for class 29 (a double), else the float word of ccm_narrow_float_encoding and a
   zero; ":" then the 8 hexadecimal digits of each (hex_digits), the zeros at the end
   dropped but the first digit kept; in float_operand_text, its value.  So a text ":" and
   1 to 16 digits (the last not 0 unless it is the only one) gives back both words, the
   dropped digits zeros (inv_ccm_float_operand_text: 1, or 0 not such a text); the constant
   is those words for class 29, and for a float any double the narrowing gives the first
   word of, with the second word zero (inv_ccm_narrow_float_encoding: its pieces)
   (inv_ccm_float_operand_text_holds: 1 when the constant is one of those, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_ccm_float_operand_text(const char *text, unsigned int *words)
{
  char digits[17];
  int length;
  if ( text[0] != ':' )
    return 0;
  length = (int)strlen(text + 1);
  if ( length < 1 || length > 16 || (int)strspn(text + 1, "0123456789ABCDEF") != length || (length > 1 && text[length] == '0') )
    return 0;
  memset(digits, '0', 16), digits[16] = 0;
  memcpy(digits, text + 1, (unsigned int)length);
  {
    char half[9];
    memcpy(half, digits, 8), half[8] = 0;
    if ( inv_hex_digits(half, 8, 0, &words[0]) != 0 )
      return 0;
    memcpy(half, digits + 8, 8);
    if ( inv_hex_digits(half, 8, 0, &words[1]) != 0 )
      return 0;
  }
  return 1;
}

int inv_ccm_float_operand_text_holds(const unsigned int *constant_words, int constant_class, const char *value)
{
  unsigned int words[2];
  InvDoublePiece pieces[16];
  int n;
  if ( !inv_ccm_float_operand_text(value, words) )
    return 0;
  if ( constant_class == 29 )
    return words[0] == constant_words[0] && words[1] == constant_words[1];
  if ( words[1] )
    return 0;
  n = inv_ccm_narrow_float_encoding(words[0], pieces, 16);
  return n > 0 && inv_ccm_narrow_float_encoding_pieces_hold(pieces, n, constant_words);
}
