#include "compiler_abi.h"
#include "scanner_token_source.h"

extern char token_message_buffer[64];
char *token_message_text(const SdsScannedTokenText *token)
{
  copy_token_text(token, token_message_buffer, 60);
  return token_message_buffer;
}
