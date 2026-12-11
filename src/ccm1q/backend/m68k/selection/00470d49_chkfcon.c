/* 00470d49 chkfcon (BINARY_TAG: string "chkfcon"; float constant fit selectors 27-30) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl nonzero(_DWORD *) __asm__("FUN_0048f850");
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words) __asm__("FUN_00493705");
extern unsigned int __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source) __asm__("FUN_004936d0");
extern int __cdecl ccm_compare_fp(const unsigned int *left, const unsigned int *right) __asm__("FUN_0048fbc8");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_chkfcon[] __asm__("s_chkfcon_%d_004ad054");
int __cdecl chkfcon(_DWORD *constant_words, int selector) __asm__("FUN_00470d49");

int __cdecl chkfcon(_DWORD *constant_words, int selector)
{
  int result; // eax
  unsigned int rounded_words[2];
  unsigned int rounded_word;

  switch ( selector )
  {
    case 27:
      result = nonzero(constant_words) == 0;
      break;
    case 28:
      ccm_narrow_float_encoding(&rounded_word, constant_words);
      ccm1q_convert_scalar_to_pair(rounded_words, &rounded_word);
      result = ccm_compare_fp(constant_words, rounded_words) == 0;
      break;
    case 29:
      result = 1;
      break;
    case 30:
      result = *constant_words == 1072693248 && !constant_words[1];
      break;
    default:
      result = ccm1q_table_failure(str_chkfcon, selector);
      break;
  }
  return result;
}
