/* Copies the text of token codes 57 through 60 from the scanner and its continuation pieces. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern size_t __cdecl replay_token_text_size(void);
extern char **__cdecl allocate_saved_token_text(char **, unsigned int);
extern char *__cdecl lib_strcpy(char *, const char *);
extern const SdsScannedTokenText *scanned_token;
extern char *__cdecl lib_strcat(char *, const char *);
char *__cdecl copy_replay_token_text(int token);

char *__cdecl copy_replay_token_text(int token)
{
  if ( token != 57 && token != 58 && token != 59 && token != 60 )
    return 0;

  char *text;
  allocate_saved_token_text(&text, replay_token_text_size());
  lib_strcpy(text, scanned_token->text);
  for ( const SdsTokenTextFragment *part = scanned_token->suffix; part; part = part->next )
    lib_strcat(text, part->text);
  return text;
}
