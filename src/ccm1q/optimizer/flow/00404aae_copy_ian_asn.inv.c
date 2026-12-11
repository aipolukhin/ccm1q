/* Inverse of copy_ian_asn (00404aae), from its code: set_ian_asn of the input with the
   minimum and flags get_ian_asn reads for the context (its flags without the scratch
   registers DAT_004bc780); the value set_ian_asn's.  So the
   entry after (the input's) and the context's pair give set_ian_asn's ways
   (inv_set_ian_asn: *flags_free); the pair read after (the context's entry, the same
   entry when they share it: then its flags hold them).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned char *index_chunks_copy_ian __asm__("DAT_004bd668");
extern unsigned int scratch_registers_copy_ian __asm__("DAT_004bc780");

static const int *entry_of(unsigned int index, unsigned int *local)
{
  const unsigned char *chunk = index_chunks_copy_ian;
  while ( chunk && *(const unsigned short *)(chunk + 4) <= index )
    index -= *(const unsigned short *)(chunk + 4), chunk = *(const unsigned char *const *)chunk;
  *local = index;
  return chunk ? (const int *)(chunk + 120 + 8 * index) : 0;
}

int inv_copy_ian_asn(const unsigned int *input, const unsigned int *context, unsigned int value, unsigned int *flags_free)
{
  unsigned int local, context_local;
  const int *entry = entry_of(input[6], &local), *source = entry_of(context[6], &context_local);
  if ( !entry || !source )
    return 0;
  return inv_set_ian_asn(entry[0], (unsigned int)entry[1], local, source[0], (unsigned int)source[1] & ~scratch_registers_copy_ian, value, flags_free);
}
