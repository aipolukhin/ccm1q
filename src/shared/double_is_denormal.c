#include "compiler_abi.h"
int __cdecl double_is_denormal(const unsigned int *words);

int __cdecl double_is_denormal(const unsigned int *words)
{
  return (words[0] & 0x7FF00000) == 0 && ((words[0] & 0xFFFFF) != 0 || words[1]);
}
