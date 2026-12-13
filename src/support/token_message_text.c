#include "compiler_abi.h"
extern int copy_token_text(int, unsigned char *, int);
extern unsigned char token_message_buffer[64];
unsigned char *token_message_text(int token)
{
  copy_token_text(token, token_message_buffer, 60);
  return token_message_buffer;
}
