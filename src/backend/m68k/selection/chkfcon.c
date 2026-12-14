#include "compiler_abi.h"
#include "instruction_rules.h"

unsigned int nonzero(unsigned int *);
unsigned int ccm_narrow_float_encoding(unsigned int *destination, const unsigned int *words);
unsigned int ccm1q_convert_scalar_to_pair(void *destination, const void *source);
int ccm_compare_fp(const unsigned int *left, const unsigned int *right);
int ccm1q_table_failure(char *Format, int);
extern char str_chkfcon[];
int chkfcon(unsigned int *constant_words, int selector)
{
  int result;
  unsigned int rounded_words[2];
  unsigned int rounded_word;

  switch ( selector )
  {
    case M68K_CONST_FLOAT_ZERO:
      result = nonzero(constant_words) == 0;
      break;
    case M68K_CONST_FLOAT_EXACT_SINGLE:
      ccm_narrow_float_encoding(&rounded_word, constant_words);
      ccm1q_convert_scalar_to_pair(rounded_words, &rounded_word);
      result = ccm_compare_fp(constant_words, rounded_words) == 0;
      break;
    case M68K_CONST_FLOAT_ANY_WIDE:
      result = 1;
      break;
    case M68K_CONST_FLOAT_ONE:
      result = *constant_words == 1072693248 && !constant_words[1];
      break;
    default:
      result = ccm1q_table_failure(str_chkfcon, selector);
      break;
  }
  return result;
}
