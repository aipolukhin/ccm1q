#include "compiler_abi.h"
#include "scanner_token_source.h"
#include "scanner_text.h"
#include "cxx_parse_state.h"

char *lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char identifier_text[SCANNER_IDENTIFIER_BYTES];
extern SdsTokenReplay *replayed_token_list;
char *lib_strcpy(char *Destination, const char *Source);
size_t lib_strlen(const char *Str);
char *lib_strncat(char *Destination, const char *Source, size_t Count);
char *lib_strcat(char *Destination, const char *Source);
void copy_token_name(void)
{
  const SdsScannedTokenText *token = scanned_token;
  size_t Count;
  const SdsTokenTextFragment *fragment;

  if (replayed_token_list) {
    lib_strncpy(identifier_text, replayed_token_list->text, SCANNER_IDENTIFIER_BYTES);
    return;
  }
  lib_strcpy(identifier_text, token->text);
  for ( fragment = token->suffix; fragment; fragment = fragment->next )
  {
    Count = (SCANNER_IDENTIFIER_BYTES - 1) - lib_strlen(identifier_text);
    if (lib_strlen(fragment->text) > Count) {
      lib_strncat(identifier_text, fragment->text, Count);
      return;
    }
    lib_strcat(identifier_text, fragment->text);
  }
}
