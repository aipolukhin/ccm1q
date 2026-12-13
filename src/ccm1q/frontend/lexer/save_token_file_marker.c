/* Creates a code-zero replay marker containing the presumed and physical names as consecutive strings. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **);
extern char presumed_name_known;
extern const SdsScannedTokenText *scanned_token;
extern size_t __cdecl lib_strlen(const char *);
extern char presumed_file_name[];
extern char source_file_name[1032];
extern char **__cdecl allocate_saved_token_text(char **, unsigned int);
extern char *__cdecl lib_strcpy(char *, const char *);
extern char replay_saved_presumed_file[1032];
extern char replay_saved_source_file[1028];
SdsSavedToken *__cdecl save_token_file_marker(void);

SdsSavedToken *__cdecl save_token_file_marker(void)
{
  SdsSavedToken *marker;
  allocate_saved_token(&marker);
  marker->next = 0;
  marker->code = 0;
  marker->presumed_name_known = presumed_name_known;
  marker->position = scanned_token->position;
  size_t presumed_length = lib_strlen(presumed_file_name);
  size_t source_length = lib_strlen(source_file_name);
  allocate_saved_token_text(&marker->text, source_length + presumed_length + 2);
  lib_strcpy(marker->text, presumed_file_name);
  lib_strcpy(marker->text + presumed_length + 1, source_file_name);
  lib_strcpy(replay_saved_presumed_file, presumed_file_name);
  lib_strcpy(replay_saved_source_file, source_file_name);
  return marker;
}
