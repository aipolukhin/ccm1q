/* Inverse of set_derivation_at (0048587c), from its code: entry `entry` past the
   header's index (a short) := {kind, payload}, the payload its value.  So the entry
   gives them back (their earlier words any). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_set_derivation_at(const InvType *header, int entry, int *kind, int *payload)
{
  const int *words = (const int *)((const char *)header->derivation_table + 8 * entry + 8 * header->derivation_index);
  *kind = words[0], *payload = words[1];
  return *payload;
}
