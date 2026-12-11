/* 00433c08 replay_token_text_size (READ: IDA. Counts scanner token text and continuation bytes including the final NUL.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern size_t __cdecl lib_strlen(const char *) __asm__("_strlen");
extern const SdsScannedTokenText *scanned_token __asm__("DAT_004a2e1c");
size_t __cdecl replay_token_text_size(void) __asm__("FUN_00433c08");

size_t __cdecl replay_token_text_size(void)
{
  size_t length = lib_strlen(scanned_token->text);
  for ( const SdsTokenTextFragment *part = scanned_token->suffix; part; part = part->next )
    length += lib_strlen(part->text);
  return length + 1;
}
