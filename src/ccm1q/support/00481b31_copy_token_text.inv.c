/* Inverse of copy_token_text (00481b31), from its code: the token's text (its +0x10 characters,
   then each chained cell's (+0x0c, the next at +0, its text at +4), empty ones passed) copied
   into the buffer up to capacity - 1 characters and a zero; the count copied the value.  So
   the buffer and the count give the token's text: exactly the buffer when fewer than
   capacity - 1 were copied, else (the buffer full) any text beginning with it
   (inv_copy_token_text: 1 with the family, 0 when the count is not the buffer's length or past
   the capacity); a token is a member when its text is so (inv_copy_token_text_holds). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_copy_token_text(const char *out_text, int copied, int capacity, InvTokenText *family)
{
  if ( copied < 0 || (size_t)copied != strlen(out_text) || copied > (capacity > 1 ? capacity - 1 : 0) )
    return 0;
  family->text = out_text, family->exact = copied < capacity - 1;
  return 1;
}

int inv_copy_token_text_holds(const InvTokenText *family, const unsigned char *token)
{
  const unsigned char *text = token + 16, *want = (const unsigned char *)family->text;
  const unsigned int *next = *(const unsigned int *const *)(token + 12);
  for ( ;; ++text, ++want )
  {
    while ( !*text && next )   /* (the next cell's text) */
    {
      const unsigned int *cell = next;
      next = (const unsigned int *)*cell, text = (const unsigned char *)(cell + 1);
    }
    if ( !*want )
      return !family->exact || !*text;
    if ( *text != *want )
      return 0;
  }
}
