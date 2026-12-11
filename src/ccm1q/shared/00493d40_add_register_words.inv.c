/* Inverse of add_register_words (00493d40), from its code: append_record_words of the header,
   the words and the two words given (as extra words, 2).  So the trace (append_record_words'
   pre-order record with the extra words it was given) gives the two words; its own effects
   are its inverse's (inv_add_register_words_member: 1 with the words in out[2], 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_add_register_words_member(const unsigned char *header, const unsigned int *words, int value, const InvDriverCall *calls, int count, unsigned int *out)
{
  if ( count != 1 || calls[0].kind != INV_DRIVER_APPEND_RECORD || calls[0].a != (unsigned int)header || calls[0].b != (unsigned int)words || calls[0].e != 2
       || (int)calls[0].value != value )
    return 0;
  out[0] = calls[0].c, out[1] = calls[0].d;
  return 1;
}
