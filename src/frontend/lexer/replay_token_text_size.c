/* Counts scanner token text and continuation bytes including the final NUL. */
#include "compiler_abi.h"
#include "scanner_text.h"
#include "cxx_parse_state.h"

size_t lib_strlen(const char *);
size_t replay_token_text_size(void)
{
  size_t length = lib_strlen(scanned_token->text);
  for ( const SdsTokenTextFragment *part = scanned_token->suffix; part; part = part->next )
    length += lib_strlen(part->text);
  return length + 1;
}
