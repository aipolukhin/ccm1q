#include "compiler_abi.h"
unsigned int *__cdecl clear_pair(unsigned int *word_pair);

unsigned int *__cdecl clear_pair(unsigned int *word_pair)
{
  *word_pair = 0;
  word_pair[1] = 0;
  return word_pair;
}
