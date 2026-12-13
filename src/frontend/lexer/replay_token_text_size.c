/* Counts scanner token text and continuation bytes including the final NUL. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern size_t __cdecl lib_strlen(const char *);
extern const SdsScannedTokenText *scanned_token;
size_t __cdecl replay_token_text_size(void);

size_t __cdecl replay_token_text_size(void)
{
  size_t length = lib_strlen(scanned_token->text);
  for ( const SdsTokenTextFragment *part = scanned_token->suffix; part; part = part->next )
    length += lib_strlen(part->text);
  return length + 1;
}
