/* Inverse of integer_kind_code (00486ebb), from its code: 0 for a header that is not an
   integer; base kind 9 enum_kind_code; 0xB bit_field_kind_code; another integer kind its
   qualifiers & 0x2F.  So a code gives the ways: not an integer (0), an enum of the sizes
   (inv_enum_kind_code), a bit field of the widths (inv_bit_field_kind_code), another
   integer whose qualifiers & 0x2F is the code: their number. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_integer_kind_code(int code, InvIntegerKindCode *ways)
{
  memset(ways, 0, sizeof(*ways));
  ways->not_integer = code == 0;
  inv_enum_kind_code(code, &ways->enum_sizes);
  ways->enumerated = ways->enum_sizes.except || ways->enum_sizes.count;
  ways->bit_field_pairs = inv_bit_field_kind_code(code, ways->widths);
  ways->bit_field = ways->bit_field_pairs > 0;
  ways->other = (code & ~0x2f) == 0;
  return ways->not_integer + ways->enumerated + ways->bit_field + ways->other;
}
