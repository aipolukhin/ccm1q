/* Inverse of plain_tagged_type (0042f5ed), from its code: 1 for a type header without
   derivations (+1 0) whose kind (low nibble) is 9, 10 or 12, else 0.  So the value is
   read by the same rule (inv_plain_tagged_type_holds: 1 when it is the call's, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_plain_tagged_type_holds(const unsigned char *header, int value)
{
  int kind = header[0] & 15;
  return value == (!header[1] && (kind == 9 || kind == 10 || kind == 12));
}
