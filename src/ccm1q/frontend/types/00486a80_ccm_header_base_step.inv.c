/* Inverse of ccm_header_base_step (00486a80), from its code: the destination has the
   source's kind and table, one derivation less (a byte), and the index one more when the
   source's is not negative (a short: 32767 gives -32768), else 0.  So the source has the
   destination's kind and table, one derivation more, and the index: one less for an
   index >= 1, any of -32768..-1 for 0, 32767 for -32768; no source for the other
   negative indices. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_header_base_step(const InvType *destination, InvType *source, int *index_low, int *index_high)
{
  int index = destination->derivation_index;
  source->kind_qualifiers = destination->kind_qualifiers;
  source->derivation_count = (unsigned char)(destination->derivation_count + 1);
  source->derivation_table = destination->derivation_table;
  if ( index >= 1 )
    *index_low = *index_high = index - 1;
  else if ( index == 0 )
    *index_low = -32768, *index_high = -1;
  else if ( index == -32768 )
    *index_low = *index_high = 32767;
  else
    return 0;
  source->derivation_index = (short)*index_high;
  return 1;
}
