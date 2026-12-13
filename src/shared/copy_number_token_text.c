#include "compiler_abi.h"
extern char *__cdecl lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char identifier_text;
extern int replayed_token_list;
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int scanned_token;
extern size_t __cdecl lib_strlen(const char *Str);
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_numeric_token_overflows_buffer[];
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
char *copy_number_token_text();

char *copy_number_token_text()
{
  char *result;
  size_t Count;
  char *i;

  if ( replayed_token_list )
    return lib_strncpy(&identifier_text, *(const char **)(replayed_token_list + 16), 0x100u);
  lib_strcpy(&identifier_text, (const char *)(scanned_token + 16));
  result = *(char **)(scanned_token + 12);
  for ( i = result; i; i = *(char **)i )
  {
    Count = 255 - lib_strlen(&identifier_text);
    if ( lib_strlen(i + 4) > Count )
    {
      lib_strncat(&identifier_text, i + 4, Count);
      return (char *)ccm_raw_template_message(str_numeric_token_overflows_buffer);
    }
    lib_strcat(&identifier_text, i + 4);
    result = *(char **)i;
  }
  return result;
}
