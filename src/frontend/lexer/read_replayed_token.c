/* Advances to the next saved token, applies embedded file-name markers, and restores token text and diagnostic position. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern size_t __cdecl lib_strlen(const char *);
extern char *__cdecl lib_strcpy(char *, const char *);
extern char replay_saved_presumed_file[1032];
extern char presumed_file_name[];
extern char replay_saved_source_file[1028];
extern char source_file_name[1032];
extern char presumed_name_known;
extern int diagnostic_position;
int __cdecl read_replayed_token(SdsTokenReplay *stream);

int __cdecl read_replayed_token(SdsTokenReplay *stream)
{
  stream->previous = stream->current;
  SdsSavedToken *token = stream->current ? stream->current->next : stream->first;
  while ( token && !token->code )
  {
    /* Code zero records a change of presumed and physical source file. */
    const char *names = token->text;
    size_t presumed_length = lib_strlen(names);
    token = token->next;
    lib_strcpy(replay_saved_presumed_file, presumed_file_name);
    lib_strcpy(replay_saved_source_file, source_file_name);
    lib_strcpy(presumed_file_name, names);
    lib_strcpy(source_file_name, names + presumed_length + 1);
  }
  stream->current = token;
  if ( !token )
    return 63;

  stream->text = token->text;
  presumed_name_known = token->presumed_name_known;
  diagnostic_position = token->position;
  return token->code;
}
