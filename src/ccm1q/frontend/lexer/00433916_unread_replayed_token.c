/* 00433916 unread_replayed_token (READ: IDA. Moves the replay cursor back one token and restores the associated diagnostic position and saved file names where required.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300");
extern char str_ungetstok[] __asm__("s_ungetstok_004a5ac8");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern int diagnostic_position __asm__("DAT_004bdcac");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char presumed_file_name[] __asm__("DAT_004a2e30");
extern char replay_saved_presumed_file[1032] __asm__("DAT_004b7b38");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char replay_saved_source_file[1028] __asm__("DAT_004b7730");
char *__cdecl unread_replayed_token(SdsTokenReplay *stream) __asm__("FUN_00433916");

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
