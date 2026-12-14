#include "compiler_abi.h"
#include "scanner_text.h"
#include "cxx_parse_state.h"

char *lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char identifier_text;
extern SdsTokenReplay *replayed_token_list;
char *lib_strcpy(char *Destination, const char *Source);
extern int scanned_token;
size_t lib_strlen(const char *Str);
char *lib_strncat(char *Destination, const char *Source, size_t Count);
int ccm_raw_template_message(char *Source);
extern char str_numeric_token_overflows_buffer[];
char *lib_strcat(char *Destination, const char *Source);
char *copy_number_token_text(void)
{
  const SdsScannedTokenText *token = (const SdsScannedTokenText *)scanned_token;
  size_t Count;
  const SdsTokenTextFragment *fragment;

  if ( replayed_token_list )
    return lib_strncpy(&identifier_text, replayed_token_list->text, 0x100u);
  lib_strcpy(&identifier_text, token->text);
  for ( fragment = token->suffix; fragment; fragment = fragment->next )
  {
    Count = 255 - lib_strlen(&identifier_text);
    if ( lib_strlen(fragment->text) > Count )
    {
      lib_strncat(&identifier_text, fragment->text, Count);
      return (char *)ccm_raw_template_message(str_numeric_token_overflows_buffer);
    }
    lib_strcat(&identifier_text, fragment->text);
  }
  return 0;
}
