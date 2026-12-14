/* Seek a dollar marker, consuming its selector if one is requested. */
#include "compiler_abi.h"
#include "template_output.h"

char *lib_strchr(const char *text, int character);
size_t lib_strlen(const char *text);
const char *ccm_skip_fragment(const char *text, int selector)
{
  const char *cursor = text;
  const char *marker;
  while ((marker = lib_strchr(cursor, '$')))
  {
    if (!selector)
      return marker;
    if (marker[1] == selector)
      return (marker + 2);
    cursor = marker + 1;
  }
  return (cursor + lib_strlen(cursor));
}
