/* Inverse of copy_string_token (00481890), from its code: the tokenizer begun on the string
   token's text (tok_begin of its +0x11, after the opening quote, its cells +0x0c, the
   quote '"'); its characters read (tok_chr) and, but the 0 ones, stored into the buffer
   while it has room for them and the terminator (the size less one); the closing quote
   the terminator and the value 1; a full buffer the terminator and the value 0.  So the
   trace of those calls is a member when the buffer now holds the characters read in that
   rule and the value its (inv_copy_string_token_member: 1, or 0); each call's effects are
   its inverse's. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_copy_string_token_member(const unsigned char *token, const char *out, int size, int value, const InvDriverCall *calls, int count)
{
  int at = 1, left = size - 1, k = 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_TOK_BEGIN || calls[0].a != (unsigned int)(token + 17) || calls[0].b != *(const unsigned int *)(token + 12)
       || calls[0].c != 34 )
    return 0;
  for ( ;; )
  {
    const InvDriverCall *c;
    int ch;
    if ( at >= count || (c = &calls[at++])->kind != INV_DRIVER_TOK_CHR )
      return 0;
    if ( c->d )
      return at == count && out[k] == 0 && value == 1;
    if ( !(ch = (int)c->value) )
      continue;
    if ( !left-- )
      return at == count && out[k] == 0 && value == 0;
    if ( out[k++] != (char)ch )
      return 0;
  }
}
