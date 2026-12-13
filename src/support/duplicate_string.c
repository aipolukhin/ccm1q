#include "compiler_abi.h"
extern size_t lib_strlen(const char *Str);
extern int malloc_or_fatal(size_t Size);
extern char *lib_strcpy(char *Destination, const char *Source);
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
