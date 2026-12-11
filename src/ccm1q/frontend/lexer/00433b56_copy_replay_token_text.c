/* 00433b56 copy_replay_token_text (READ: IDA. Copies the text of token codes 57 through 60 from the scanner and its continuation pieces.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern size_t __cdecl replay_token_text_size(void) __asm__("FUN_00433c08");
extern char **__cdecl allocate_saved_token_text(char **, unsigned int) __asm__("FUN_00429c29");
extern char *__cdecl lib_strcpy(char *, const char *) __asm__("FUN_00496ee0");
extern const SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
extern char *__cdecl lib_strcat(char *, const char *) __asm__("FUN_00496ef0");
char *__cdecl copy_replay_token_text(int token) __asm__("FUN_00433b56");

char *__cdecl copy_replay_token_text(int token)
{
  if ( token != 57 && token != 58 && token != 59 && token != 60 )
    return nullptr;

  char *text;
  allocate_saved_token_text(&text, replay_token_text_size());
  lib_strcpy(text, scanned_token->text);
  for ( const SdsTokenTextFragment *part = scanned_token->suffix; part; part = part->next )
    lib_strcat(text, part->text);
  return text;
}
