#include "compiler_abi.h"
extern unsigned int __cdecl nonzero(unsigned int *);
extern unsigned int __cdecl ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);
extern unsigned int __cdecl ccm1q_convert_scalar_to_pair(void *destination, const void *source);
extern int __cdecl ccm_compare_fp(const unsigned int *left, const unsigned int *right);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_chkfcon[];
int __cdecl chkfcon(unsigned int *constant_words, int selector);

int __cdecl chkfcon(unsigned int *constant_words, int selector)
{
  int result;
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
