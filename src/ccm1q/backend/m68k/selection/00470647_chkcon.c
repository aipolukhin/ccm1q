/* 00470647 chkcon (BINARY_TAG: string "chkcon"; integer constant fit selector) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_adjust_constant_bits(int, int) __asm__("FUN_0048808f");
extern _DWORD __cdecl constant_fits_width(int, int) __asm__("FUN_0048f644");
extern _DWORD __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern _DWORD __cdecl fits_unsigned(int, int) __asm__("FUN_0048f5b0");
extern int __cdecl is_single_bit_in(int constant_word, int selector, int type_header_address) __asm__("FUN_0040cfb8");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_chkcon[] __asm__("s_chkcon_%d_004ad048");
int __cdecl chkcon(int constant_word, int selector, int type_header_address) __asm__("FUN_00470647");

int __cdecl chkcon(int constant_word, int selector, int type_header_address)
{
  int result; // eax
  int adjusted_word; // eax

  switch ( selector )
  {
    case 1:
      result = constant_word == 0;
      break;
    case 2:
      result = constant_word != 0;
      break;
    case 3:
      result = constant_word == 1;
      break;
    case 4:
      result = constant_word == 2;
      break;
    case 5:
      result = constant_word == 3;
      break;
    case 6:
      result = constant_word == 4;
      break;
    case 7:
      result = constant_word == 8;
      break;
    case 8:
      result = constant_word == 16;
      break;
    case 9:
      result = constant_word == 32;
      break;
    case 10:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -1;
      break;
    case 11:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -2;
      break;
    case 12:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -4;
      break;
    case 13:
      result = ccm_adjust_constant_bits(constant_word, type_header_address) == -8;
      break;
    case 14:
      result = constant_fits_width(constant_word, 8);
      break;
    case 15:
      result = fits_signed(constant_word, 8);
      break;
    case 16:
      result = constant_fits_width(constant_word, 16);
      break;
    case 17:
      result = fits_signed(constant_word, 16);
      break;
    case 18:
      result = constant_fits_width(constant_word, 32);
      break;
    case 19:
      result = fits_signed(constant_word, 8) && fits_signed(constant_word + 4, 8);
      break;
    case 20:
      result = fits_signed(constant_word, 8) && fits_signed(constant_word + 8, 8);
      break;
    case 21:
      result = fits_signed(constant_word, 16) && fits_signed(constant_word + 4, 16);
      break;
    case 22:
      result = fits_signed(constant_word, 16) && fits_signed(constant_word + 8, 16);
      break;
    case 23:
      result = fits_unsigned(constant_word - 1, 3);
      break;
    case 24:
      adjusted_word = ccm_adjust_constant_bits(constant_word, type_header_address);
      result = fits_unsigned(-adjusted_word - 1, 3);
      break;
    case 25:
      result = fits_unsigned(constant_word - 1, 4);
      break;
    case 26:
      result = fits_unsigned(constant_word - 1, 5);
      break;
    case 31:
      result = is_single_bit_in((unsigned __int8)constant_word, 0, 8);
      break;
    case 32:
      result = is_single_bit_in((unsigned __int16)constant_word, 0, 16);
      break;
    case 33:
      result = is_single_bit_in((unsigned __int16)constant_word, 0, 8);
      break;
    case 34:
      result = is_single_bit_in((unsigned __int16)constant_word, 8, 16);
      break;
    case 35:
      result = is_single_bit_in(constant_word, 0, 32);
      break;
    case 36:
      result = is_single_bit_in(constant_word, 0, 8);
      break;
    case 37:
      result = is_single_bit_in(constant_word, 8, 16);
      break;
    case 38:
      result = is_single_bit_in(constant_word, 16, 24);
      break;
    case 39:
      result = is_single_bit_in(constant_word, 24, 32);
      break;
    case 40:
      result = is_single_bit_in((unsigned __int8)~(_BYTE)constant_word, 0, 8);
      break;
    case 41:
      result = is_single_bit_in((unsigned __int16)~(_WORD)constant_word, 0, 16);
      break;
    case 42:
      result = is_single_bit_in((unsigned __int16)~(_WORD)constant_word, 0, 8);
      break;
    case 43:
      result = is_single_bit_in((unsigned __int16)~(_WORD)constant_word, 8, 16);
      break;
    case 44:
      result = is_single_bit_in(~constant_word, 0, 32);
      break;
    case 45:
      result = is_single_bit_in(~constant_word, 0, 8);
      break;
    case 46:
      result = is_single_bit_in(~constant_word, 8, 16);
      break;
    case 47:
      result = is_single_bit_in(~constant_word, 16, 24);
      break;
    case 48:
      result = is_single_bit_in(~constant_word, 24, 32);
      break;
    case 49:
      result = fits_signed(constant_word, 7);
      break;
    case 50:
      result = fits_signed(constant_word, 6);
      break;
    case 51:
      result = fits_signed(constant_word, 5);
      break;
    default:
      result = ccm1q_table_failure(str_chkcon, selector);
      break;
  }
  return result;
}
