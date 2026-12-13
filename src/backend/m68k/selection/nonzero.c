/* Test the magnitude words of an encoded floating value, treating both signs of zero
 * alike. */
#include "compiler_abi.h"
int __cdecl nonzero(unsigned int *words);

int __cdecl nonzero(unsigned int *words)
{
  return (*words & 0x7FFFFFFF) != 0 || words[1];
}
