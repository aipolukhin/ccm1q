/* Appends a scanned token, including text when needed, and emits a file-name marker when source context changes. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSavedToken *__cdecl save_token_file_marker(void);
extern SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *, SdsTokenReplay *);
extern int __cdecl lib_strcmp(const char *, const char *);
extern char replay_saved_presumed_file[1032];
extern char presumed_file_name[];
extern char replay_saved_source_file[1028];
extern char source_file_name[1032];
extern SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **);
extern char presumed_name_known;
extern const SdsScannedTokenText *scanned_token;
extern char *__cdecl copy_replay_token_text(int);
SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code);

SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code)
{
  if ( lib_strcmp(replay_saved_presumed_file, presumed_file_name)
      || lib_strcmp(replay_saved_source_file, source_file_name) )
    append_saved_token(save_token_file_marker(), stream);

  SdsSavedToken *saved;
  allocate_saved_token(&saved);
  saved->next = 0;
  saved->code = code;
  saved->presumed_name_known = presumed_name_known;
  saved->position = scanned_token->position;
  saved->text = copy_replay_token_text(code);
  return append_saved_token(saved, stream);
}
