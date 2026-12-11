/* Inverse of duplicate_string (00490e90), from its code: none for none; else a block of the
   string's length plus one (malloc_or_fatal) with the string copied (strcpy), the value
   the block.  So a value none has the one preimage none; another value the strings equal
   to its text (inv_duplicate_string_holds: 1 when the source given is one, 0 not; the
   block's allocation is malloc_or_fatal's). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_duplicate_string_holds(const char *source, const char *value)
{
  if ( !source || !value )
    return !source && !value;
  return value != source && !strcmp(value, source);
}
