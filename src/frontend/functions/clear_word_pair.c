#include "compiler_abi.h"
unsigned int *__cdecl clear_word_pair(unsigned int *words);

unsigned int *__cdecl clear_word_pair(unsigned int *words)
{
  *words = 0;
  words[1] = 0;
  return words;
}
