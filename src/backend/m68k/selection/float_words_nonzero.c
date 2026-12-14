/* Test the magnitude words of an encoded floating value, treating both signs of zero
 * alike. */
#include "compiler_abi.h"
#include "float_arithmetic.h"

int float_words_nonzero(const unsigned int *words)
{
  return (*words & 0x7FFFFFFF) != 0 || words[1];
}
