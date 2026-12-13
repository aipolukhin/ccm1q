#include "compiler_abi.h"
#include "cxx_parse_state.h"

/* O(n) time and O(1) space. Copy active entries back to front and leave
 * the destination's reserved word and inactive entries in place. */
int cxx_copy_lookup_state(SdsClassLookupState *destination, const SdsClassLookupState *source)
{
  int count = source->depth;
  destination->depth = count;
  for ( int remaining = count; remaining > 0; )
  {
    --remaining;
    destination->scopes[remaining] = source->scopes[remaining];
  }
  return count < 0 ? count : 0;
}
