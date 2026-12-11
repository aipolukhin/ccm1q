/* Inverse of make_tagged_type (0045528d), from its code: the header's kind byte 10 for a
   tag record of class 't' (+0x14), 12 for 'v', 9 for 'x' (another class leaves it), no
   derivations (+1 0), a new one-entry table (allocate_derivation_table) at +4, index 0,
   entry 0 {0, the record} (set_derivation_at), the value its (the record).  So the header
   now gives the record (its entry 0) and the kind (the class's, or the byte before for
   another class); inv_make_tagged_type_holds: 1 when the header and the value are so,
   0 not. */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_make_tagged_type_holds(const InvType *header, const unsigned char *record, unsigned char kind_before, int value)
{
  int kind, payload;
  signed char c = (signed char)record[20];
  unsigned char expected = c == 't' ? 10 : c == 'v' ? 12 : c == 'x' ? 9 : kind_before;
  if ( header->kind_qualifiers != expected || header->derivation_count || header->derivation_index || !header->derivation_table )
    return 0;
  inv_set_derivation_at(header, 0, &kind, &payload);
  return kind == 0 && payload == (int)record && value == (int)record;
}
