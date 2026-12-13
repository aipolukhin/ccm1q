/* Moves the replay cursor back one token and restores the associated diagnostic position and saved file names where required. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *);
extern char str_ungetstok[];
extern char presumed_name_known;
extern int diagnostic_position;
extern char *__cdecl lib_strcpy(char *, const char *);
extern char presumed_file_name[];
extern char replay_saved_presumed_file[1032];
extern char source_file_name[1032];
extern char replay_saved_source_file[1028];
char *__cdecl unread_replayed_token(SdsTokenReplay *stream);

char *__cdecl unread_replayed_token(SdsTokenReplay *stream)
{
  if ( stream->current == stream->previous )
    ccm_template_error(str_ungetstok);
  SdsSavedToken *current = stream->current;
  SdsSavedToken *previous = stream->previous;
  stream->current = previous;
  if ( previous )
  {
    stream->text = previous->text;
    presumed_name_known = previous->presumed_name_known;
    diagnostic_position = previous->position;
    if ( previous->next == current )
    {
      lib_strcpy(presumed_file_name, replay_saved_presumed_file);
      return lib_strcpy(source_file_name, replay_saved_source_file);
    }
  }
  return (char *)previous;
}
