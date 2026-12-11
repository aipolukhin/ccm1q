/* Inverse of get_ian_asn (00406540), from its code: the input's index (+0x18) walked down
   the index chunks (DAT_004bd668: counts +4) to its entry (+0x78 + 8 i), the value its
   minimum and its flags without scratch_registers (an index past the chunks: the template
   error).  So a value gives the indices of the entries with that minimum and those flags
   (any scratch bits): their number, the first *max in indices[]. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *index_chunks_get __asm__("DAT_004bd668");
extern unsigned int scratch_registers_get __asm__("DAT_004bc780");

int inv_get_ian_asn(int minimum, unsigned int flags, unsigned int *indices, int max)
{
  const unsigned char *chunk;
  unsigned int base = 0, k;
  int n = 0;
  if ( flags & scratch_registers_get )
    return 0;
  for ( chunk = index_chunks_get; chunk; base += *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk )
    for ( k = 0; k < *(const unsigned short *)(chunk + 4); ++k )
    {
      const int *entry = (const int *)(chunk + 120 + 8 * k);
      if ( entry[0] == minimum && ((unsigned int)entry[1] & ~scratch_registers_get) == flags && n++ < max )
        indices[n - 1] = base + k;
    }
  return n;
}
