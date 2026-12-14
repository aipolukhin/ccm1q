#include "compiler_abi.h"
#include "driver_source.h"

char *lib_strchr(const char *Str, int Val);
size_t lib_strlen(const char *Str);
void next_path_element(const char **cursor, const char **element, unsigned int *element_length)
{
  const char *separator;

  *element = *cursor;
  separator = lib_strchr(*cursor, ';');
  if ( separator )
  {
    *element_length = separator - *cursor;
    *cursor = separator + 1;
  }
  else
  {
    *element_length = lib_strlen(*cursor);
    *cursor = 0;
  }
}
