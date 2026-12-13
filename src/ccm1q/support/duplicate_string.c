#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl malloc_or_fatal(size_t Size);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
char *__cdecl duplicate_string(char *text);

char *__cdecl duplicate_string(char *text)
{
  size_t length;
  char *copy;

  if ( !text )
    return 0;
  length = lib_strlen(text);
  copy = (char *)malloc_or_fatal(length + 1);
  return lib_strcpy(copy, text);
}
