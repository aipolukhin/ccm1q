/* Inverse of copy_derivations (004291b8), from its code: memcpy of count 8-byte entries.
   So the source's entries are the destination's. */
#include "ccm1q_raw.h"
#include "inverse.h"

void inv_copy_derivations(const void *destination, int entry_count, void *read)
{
  memcpy(read, destination, 8 * (unsigned int)entry_count);
}
