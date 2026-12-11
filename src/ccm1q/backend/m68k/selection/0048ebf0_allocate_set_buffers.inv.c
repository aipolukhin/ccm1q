/* Inverse of allocate_set_buffers (0048ebf0), from its code: for a set header (count
   +8 byte, buffer bytes +0x0c word) the descriptors (4 per buffer) and the buffers (count
   times bytes) by allocate_counted_new; their addresses in the descriptors (bytes apart),
   the descriptors in the header's table (+0x20) at the slot, returned; the buffers failing
   the descriptors released (release_counted_block), 0; the descriptors failing, 0.  So a
   result gives: nonzero (1) the descriptors holding consecutive buffers, at the table's
   slot (its word before any), both blocks allocated (allocate_counted_new, memory: no
   data); 0 (2) the descriptors failing, or (4) the buffers failing, the descriptors
   released (inv_release_counted_block: the count back).  The ways, 0 when none. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_allocate_set_buffers(const unsigned char *set, int slot, const unsigned int *result)
{
  unsigned int count = set[8], bytes = *(const unsigned short *)(set + 12), k;
  if ( !result )
    return 2 | 4;
  if ( (*(const unsigned int *const *)(set + 32))[slot] != (unsigned int)result )
    return 0;
  for ( k = 1; k < count; ++k )
    if ( result[k] != result[0] + k * bytes )
      return 0;
  return 1;
}
