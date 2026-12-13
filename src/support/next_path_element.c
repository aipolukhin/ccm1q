#include "compiler_abi.h"
extern char *lib_strchr(const char *Str, int Val);
extern size_t lib_strlen(const char *Str);
const char **next_path_element(const char **cursor, const char **element, size_t *element_length)
{
  char *separator;

  *element = *cursor;
  separator = lib_strchr(*cursor, 59);
  if ( separator )
  {
    *element_length = separator - *cursor;
    *cursor = separator + 1;
    return (const char **)(separator + 1);
  }
  else
  {
    *element_length = lib_strlen(*cursor);
    *cursor = 0;
    return cursor;
  }
}
