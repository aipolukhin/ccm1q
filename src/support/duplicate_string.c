#include "compiler_abi.h"

size_t lib_strlen(const char *Str);
int malloc_or_fatal(size_t Size);
char *lib_strcpy(char *Destination, const char *Source);
char *duplicate_string(char *text)
{
  size_t length;
  char *copy;

  if ( !text )
    return 0;
  length = lib_strlen(text);
  copy = (char *)malloc_or_fatal(length + 1);
  return lib_strcpy(copy, text);
}
