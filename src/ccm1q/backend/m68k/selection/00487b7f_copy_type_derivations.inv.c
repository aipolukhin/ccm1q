/* Inverse of copy_type_derivations (00487b7f), from its code: the destination gets the
   kind and count, the index when not positive (else 0), and when there are entries (or
   extra room) a new table with derivation_entry_count entries copied from the source's
   index (or 0) on.  So the source has the destination's kind and count, its index: the
   destination's when negative, else 0 or any positive (*positive_any); its entries are the
   destination's (the table's address lost). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_copy_type_derivations(const InvType *destination, InvType *source, int *positive_any, int *entries)
{
  source->kind_qualifiers = destination->kind_qualifiers, source->derivation_count = destination->derivation_count;
  source->derivation_index = destination->derivation_index;
  source->derivation_table = destination->derivation_table;
  *positive_any = destination->derivation_index == 0;
  *entries = derivation_entry_count_inverse(source);
  return destination->derivation_index <= 0;
}
