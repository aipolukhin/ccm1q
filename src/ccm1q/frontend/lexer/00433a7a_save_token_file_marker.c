/* 00433a7a save_token_file_marker (READ: IDA. Creates a code-zero replay marker containing the presumed and physical names as consecutive strings.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **) __asm__("FUN_00429c01");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern const SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
extern char presumed_file_name[] __asm__("DAT_004a2e30");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern char **__cdecl allocate_saved_token_text(char **, unsigned int) __asm__("FUN_00429c29");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern char replay_saved_presumed_file[1032] __asm__("DAT_004b7b38");
extern char replay_saved_source_file[1028] __asm__("DAT_004b7730");
SdsSavedToken *__cdecl save_token_file_marker(void) __asm__("FUN_00433a7a");

SdsSavedToken *__cdecl save_token_file_marker(void)
{
  SdsSavedToken *marker;
  allocate_saved_token(&marker);
  marker->next = nullptr;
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
