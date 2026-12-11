/* Inverse of double_to_integer (004944d7), from its code: the double unpacked (ccm_decode_fp:
   the sign flag, the exponent e and mantissa hi with the implicit bit) and the magnitude V =
   hi >> (31 - e) for e in 0..31, 0 for e below 0 (31 - e past 31: zeros, denormals, every
   |x| < 1), all ones for e above 31 (decode's exponent 2047 for infinities and NaNs too); the
   word V, or -V with the sign flag, stored and returned.  By decode's exponent per field
   (0 for zero, -1022 a denormal, field - 1023, 2047), a word W is V = W (sign 0) or V = -W
   (sign 1), and V gives the boxes (InvFpBox: sign, exponent fields, 52-bit mantissa k):
   V = 0 the fields 0..1022, any k; V from 1 the field e + 1023 (e = the top bit of V) with k's
   top e bits V - 2^e (hi >> (31 - e) = 2^e + (k >> (52 - e))), the rest any; V all ones also
   the fields 1055..2047, any k.  (inv_double_to_integer: the boxes; a double is a member by
   inv_double_to_integer_holds.) */
#include "ccm1q_raw.h"
#include "inverse.h"

#define KMAX 0xfffffffffffffull

static int box(InvFpBox *boxes, int n, int max, int sign, int field_low, int field_high, unsigned long long k_low, unsigned long long k_high)
{
  if ( n >= max )
    return n;
  boxes[n].sign = sign, boxes[n].field_low = field_low, boxes[n].field_high = field_high, boxes[n].k_low = k_low, boxes[n].k_high = k_high;
  return n + 1;
}

int inv_double_to_integer(unsigned int word, InvFpBox *boxes, int max)
{
  int n = 0, sign, e;
  for ( sign = 0; sign < 2; ++sign )
  {
    unsigned int v = sign ? 0u - word : word;
    unsigned long long top;
    if ( !v )
    {
      n = box(boxes, n, max, sign, 0, 1022, 0, KMAX);
      continue;
    }
    e = 31 - __builtin_clz(v), top = (unsigned long long)(v - (1u << e));
    n = box(boxes, n, max, sign, e + 1023, e + 1023, top << (52 - e), ((top + 1) << (52 - e)) - 1);
    if ( v == 0xffffffffu )
      n = box(boxes, n, max, sign, 1055, 2047, 0, KMAX);
  }
  return n;
}

int inv_double_to_integer_holds(const InvFpBox *box, const unsigned int *words)
{
  return inv_ccm_multiply_fp_box_holds(box, words);
}
