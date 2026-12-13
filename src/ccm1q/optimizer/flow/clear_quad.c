#include "compiler_abi.h"
unsigned int *__cdecl clear_quad(unsigned int *words);

unsigned int *__cdecl clear_quad(unsigned int *words)
{
  *words = 0;
  words[1] = 0;
  words[2] = 0;
  words[3] = 0;
  return words;
}
