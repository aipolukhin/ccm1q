/* Inverse of derivation_kind_at (0048572d), from its code: 0 at or past the derivation
   count; at depth 0 ccm_derivation_kind; else the kind word of the table entry at depth
   past the index (or depth - 1 for an inline index).  So a kind goes back where it was
   read: past the count it must be 0, at 0 inv_ccm_derivation_kind, else into the entry.
   0 when the header cannot give it. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_derivation_kind_at(InvType *header, int depth, int kind)
{
  if ( header->derivation_count <= depth )
    return kind == 0;
  if ( !depth )
    return inv_ccm_derivation_kind(header, kind);
  ((int *)header->derivation_table)[2 * (header->derivation_index >= 0 ? depth + header->derivation_index : depth - 1)] = kind;
  return 1;
}
