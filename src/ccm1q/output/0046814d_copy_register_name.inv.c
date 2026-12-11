/* Inverse of copy_register_name (0046814d), from its code: a length one less than the
   buffer's size at most (else the template error tregname), the name's first characters
   copied (strncpy: zeros after a shorter name) and a zero after them; the value the
   buffer.  So the buffer before is lost (any); the names giving it are those whose
   characters up to the length (to their end) are the buffer's, and the length the zero's
   place (inv_copy_register_name_holds: 1 when the name, length and buffer are such, 0 not;
   -1 the template error's length). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_copy_register_name_holds(const char *name, unsigned int length, const char *buffer, int size, const char *value)
{
  unsigned int k, n;
  if ( (int)(length + 1) > size )
    return -1;
  if ( value != buffer || buffer[length] )
    return 0;
  n = (unsigned int)strnlen(name, length);
  for ( k = 0; k < length; ++k )
    if ( buffer[k] != (k < n ? name[k] : 0) )
      return 0;
  return 1;
}
