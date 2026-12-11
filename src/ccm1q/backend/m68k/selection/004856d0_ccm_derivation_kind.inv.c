/* Inverse of ccm_derivation_kind (004856d0), from its code: 0 without derivations; the
   kind word of the index's table entry; -index for an inline (negative) index.  So a kind
   goes back where it was read: none (it must be 0), the index (it must be -kind), or the
   entry's kind word (stored there).  0 when the header cannot give it. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_ccm_derivation_kind(InvType *header, int kind)
{
  if ( !header->derivation_count )
    return kind == 0;
  if ( header->derivation_index < 0 )
    return -header->derivation_index == kind;
  ((int *)header->derivation_table)[2 * header->derivation_index] = kind;
  return 1;
}
