#include "compiler_abi.h"

unsigned int *clear_word_pair(unsigned int *words)
{
  *words = 0;
  words[1] = 0;
  return words;
}
