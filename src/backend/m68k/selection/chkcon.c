#include "compiler_abi.h"
#include "instruction_rules.h"

unsigned int ccm_adjust_constant_bits(int, int);
unsigned int constant_fits_width(int, int);
unsigned int fits_signed(int, int);
unsigned int fits_unsigned(int, int);
int is_single_bit_in(int constant_word, int selector, int type_header_address);
int ccm1q_table_failure(char *Format, int);
extern char str_chkcon[];
int chkcon(int constant_word, int selector, int type_header_address)
{
  int result;
  int adjusted_word;

  switch ( selector )
  {
    case M68K_CONST_ZERO:
      result = constant_word == 0;
      break;
    case M68K_CONST_NONZERO:
      result = constant_word != 0;
      break;
    case M68K_CONST_ONE:
      result = constant_word == 1;
      break;
    case M68K_CONST_TWO:
      result = constant_word == 2;
      break;
    case M68K_CONST_THREE:
      result = constant_word == 3;
      break;
    case M68K_CONST_FOUR:
      result = constant_word == 4;
      break;
    case M68K_CONST_EIGHT:
      result = constant_word == 8;
      break;
    case M68K_CONST_SIXTEEN:
      result = constant_word == 16;
      break;
    case M68K_CONST_THIRTY_TWO:
      result = constant_word == 32;
      break;
    case M68K_CONST_ADJUSTED_MINUS_ONE:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -1;
      break;
    case M68K_CONST_ADJUSTED_MINUS_TWO:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -2;
      break;
    case M68K_CONST_ADJUSTED_MINUS_FOUR:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -4;
      break;
    case M68K_CONST_ADJUSTED_MINUS_EIGHT:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -8;
      break;
    case M68K_CONST_BYTE_WITH_SIGN:
      result = constant_fits_width(constant_word, 8);
      break;
    case M68K_CONST_SIGNED_BYTE:
      result = fits_signed(constant_word, 8);
      break;
    case M68K_CONST_WORD_WITH_SIGN:
      result = constant_fits_width(constant_word, 16);
      break;
    case M68K_CONST_SIGNED_WORD:
      result = fits_signed(constant_word, 16);
      break;
    case M68K_CONST_LONG:
      result = constant_fits_width(constant_word, 32);
      break;
    case M68K_CONST_SIGNED_BYTE_WITH_NEXT_LONG:
      result = fits_signed(constant_word, 8) && fits_signed(constant_word + 4, 8);
      break;
    case M68K_CONST_SIGNED_BYTE_WITH_THIRD_LONG:
      result = fits_signed(constant_word, 8) && fits_signed(constant_word + 8, 8);
      break;
    case M68K_CONST_SIGNED_WORD_WITH_NEXT_LONG:
      result = fits_signed(constant_word, 16) && fits_signed(constant_word + 4, 16);
      break;
    case M68K_CONST_SIGNED_WORD_WITH_THIRD_LONG:
      result = fits_signed(constant_word, 16) && fits_signed(constant_word + 8, 16);
      break;
    case M68K_CONST_ONE_THROUGH_EIGHT:
      result = fits_unsigned(constant_word - 1, 3);
      break;
    case M68K_CONST_ADJUSTED_MINUS_EIGHT_THROUGH_MINUS_ONE:
      adjusted_word = ccm_adjust_constant_bits(constant_word, type_header_address);
      result = fits_unsigned(-adjusted_word - 1, 3);
      break;
    case M68K_CONST_ONE_THROUGH_SIXTEEN:
      result = fits_unsigned(constant_word - 1, 4);
      break;
    case M68K_CONST_ONE_THROUGH_THIRTY_TWO:
      result = fits_unsigned(constant_word - 1, 5);
      break;
    case M68K_CONST_ONE_BIT_IN_BYTE:
      result = is_single_bit_in((unsigned char)constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_BIT_IN_WORD:
      result = is_single_bit_in((unsigned short)constant_word, 0, 16);
      break;
    case M68K_CONST_ONE_BIT_IN_WORD_LOW_BYTE:
      result = is_single_bit_in((unsigned short)constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_BIT_IN_WORD_HIGH_BYTE:
      result = is_single_bit_in((unsigned short)constant_word, 8, 16);
      break;
    case M68K_CONST_ONE_BIT_IN_LONG:
      result = is_single_bit_in(constant_word, 0, 32);
      break;
    case M68K_CONST_ONE_BIT_IN_LONG_LOW_BYTE:
      result = is_single_bit_in(constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_BIT_IN_LONG_SECOND_BYTE:
      result = is_single_bit_in(constant_word, 8, 16);
      break;
    case M68K_CONST_ONE_BIT_IN_LONG_THIRD_BYTE:
      result = is_single_bit_in(constant_word, 16, 24);
      break;
    case M68K_CONST_ONE_BIT_IN_LONG_HIGH_BYTE:
      result = is_single_bit_in(constant_word, 24, 32);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_BYTE:
      result = is_single_bit_in((unsigned char)~(unsigned char)constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_WORD:
      result = is_single_bit_in((unsigned short)~(unsigned short)constant_word, 0, 16);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_WORD_LOW_BYTE:
      result = is_single_bit_in((unsigned short)~(unsigned short)constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_WORD_HIGH_BYTE:
      result = is_single_bit_in((unsigned short)~(unsigned short)constant_word, 8, 16);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_LONG:
      result = is_single_bit_in(~constant_word, 0, 32);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_LONG_LOW_BYTE:
      result = is_single_bit_in(~constant_word, 0, 8);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_LONG_SECOND_BYTE:
      result = is_single_bit_in(~constant_word, 8, 16);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_LONG_THIRD_BYTE:
      result = is_single_bit_in(~constant_word, 16, 24);
      break;
    case M68K_CONST_ONE_CLEAR_BIT_IN_LONG_HIGH_BYTE:
      result = is_single_bit_in(~constant_word, 24, 32);
      break;
    case M68K_CONST_SIGNED_SEVEN_BITS:
      result = fits_signed(constant_word, 7);
      break;
    case M68K_CONST_SIGNED_SIX_BITS:
      result = fits_signed(constant_word, 6);
      break;
    case M68K_CONST_SIGNED_FIVE_BITS:
      result = fits_signed(constant_word, 5);
      break;
    default:
      result = ccm1q_table_failure(str_chkcon, selector);
      break;
  }
  return result;
}
