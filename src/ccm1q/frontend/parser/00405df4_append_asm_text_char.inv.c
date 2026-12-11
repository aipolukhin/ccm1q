/* Inverse of append_asm_text_char (00405df4), from its code: a record whose length byte
   (+4, signed, compared unsigned: 57 or more, or negative) is ended (a zero at its length) and a new record (the pool's
   68 bytes) of its kind (+5) chained after it (word 0) with +6 1, no next and length 0;
   then the character stored at the length of the record now and the length one more; the
   value that record.  So the record given and the value tell which: the same (the
   character the last, the length before one less) or a new one chained (the given ended
   at 57 or more, the new one length 1) (inv_append_asm_text_char: 1 and the character in
   *character when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_append_asm_text_char(const unsigned char *given, const unsigned char *value, signed char *character)
{
  int length = (signed char)value[4];
  if ( length < 1 )
    return 0;
  if ( value != given )
  {
    int before = (signed char)given[4];
    /* (full: the length byte, sign-extended, unsigned 57 or more: a negative one too) */
    if ( *(const unsigned char *const *)given != value || (unsigned int)before < 0x39 || given[8 + before] || value[5] != given[5] || value[6] != 1 || *(const unsigned int *)value
         || length != 1 )
      return 0;
  }
  else if ( (unsigned int)(length - 1) >= 0x39 )
    return 0;
  *character = (signed char)value[8 + length - 1];
  return 1;
}
