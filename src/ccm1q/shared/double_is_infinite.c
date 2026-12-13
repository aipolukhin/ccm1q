#include "compiler_abi.h"
int __cdecl double_is_infinite(const unsigned int *words);

int __cdecl double_is_infinite(const unsigned int *words)
{
  return (words[0] & 0x7FFFFFFF) == 0x7FF00000 && !words[1];
}
