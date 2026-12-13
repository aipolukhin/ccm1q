/* Seek a dollar marker, consuming its selector if one is requested. */
#include "compiler_abi.h"

extern char *lib_strchr(const char *text, int character);
extern size_t lib_strlen(const char *text);
unsigned char *ccm_skip_fragment(unsigned char *text, int selector)
{
  char *cursor = (char *)text;
  char *marker;
  while ((marker = lib_strchr(cursor, '$')))
  {
    if (!selector)
      return (unsigned char *)marker;
    if (marker[1] == selector)
      return (unsigned char *)(marker + 2);
    cursor = marker + 1;
  }
  return (unsigned char *)(cursor + lib_strlen(cursor));
}
