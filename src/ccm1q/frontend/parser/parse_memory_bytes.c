#include "compiler_abi.h"
extern long __cdecl lib_strtol(const char *, char **, int);
int __cdecl parse_memory_bytes(const char *text, char **end, int radix);

int __cdecl parse_memory_bytes(const char *text, char **end, int radix)
{
  unsigned int bytes = lib_strtol(text, end, radix);

  if (*end == text)
    return 0;
  if (**end == 'k' || **end == 'K')
  {
    bytes <<= 10;
    ++*end;
  }
  else if (**end == 'm' || **end == 'M')
  {
    bytes <<= 20;
    ++*end;
  }
  return (int)bytes;
}
