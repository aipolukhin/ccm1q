/* 004339c7 record_scanned_token (READ: IDA. Appends a scanned token, including text when needed, and emits a file-name marker when source context changes.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsSavedToken *__cdecl save_token_file_marker(void) __asm__("FUN_00433a7a");
extern SdsSavedToken *__cdecl append_saved_token(SdsSavedToken *, SdsTokenReplay *) __asm__("FUN_00433c72");
extern int __cdecl lib_strcmp(const char *, const char *) __asm__("_strcmp");
extern char replay_saved_presumed_file[1032] __asm__("DAT_004b7b38");
extern char presumed_file_name[] __asm__("DAT_004a2e30");
extern char replay_saved_source_file[1028] __asm__("DAT_004b7730");
extern char source_file_name[1032] __asm__("DAT_004a3238");
extern SdsSavedToken **__cdecl allocate_saved_token(SdsSavedToken **) __asm__("FUN_00429c01");
extern char presumed_name_known __asm__("DAT_004bdcb5");
extern const SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
extern char *__cdecl copy_replay_token_text(int) __asm__("FUN_00433b56");
SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code) __asm__("FUN_004339c7");

SdsSavedToken *__cdecl record_scanned_token(SdsTokenReplay *stream, int code)
{
  if ( lib_strcmp(replay_saved_presumed_file, presumed_file_name)
      || lib_strcmp(replay_saved_source_file, source_file_name) )
    append_saved_token(save_token_file_marker(), stream);

  SdsSavedToken *saved;
  allocate_saved_token(&saved);
  saved->next = nullptr;
  saved->code = code;
  saved->presumed_name_known = presumed_name_known;
  saved->position = scanned_token->position;
  saved->text = copy_replay_token_text(code);
  return append_saved_token(saved, stream);
}
