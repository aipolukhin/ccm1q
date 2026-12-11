/* 004337f8 read_replayed_token (READ: IDA. Advances to the next saved token, applies embedded file-name markers, and restores token text and diagnostic position.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char replay_saved_presumed_file[1032] __asm__("DAT_004b7b38");
extern char presumed_file_name[] __asm__("DAT_004a2e30");
extern char replay_saved_source_file[1028] __asm__("DAT_004b7730");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern int diagnostic_position __asm__("DAT_004bdcac");
int __cdecl read_replayed_token(SdsTokenReplay *stream) __asm__("FUN_004337f8");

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
