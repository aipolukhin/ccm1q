/* Inverse of chkfcon (00470d49), from its switch: 27 a zero (nonzero 0); 28 a double the
   float narrowing gives back (narrow_float_encoding, convert_scalar_to_pair, compare 0);
   29 always; 30 exactly 1.0.  So a kind and value give the doubles: 27 the two zeros; 28
   the zeros, the infinities and the normal doubles of exponent fields 897..1150 whose low
   29 mantissa bits are 0 (narrowing traps on 866..896 and NaNs: outside the build); 29 all;
   30 1.0 — as pieces (complement for 0). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_chkfcon(int kind, int value, InvDoublePiece *pieces, int *complement)
{
  int n = 0, sign;
  *complement = !value;
  switch ( kind )
  {
    case 27:
      for ( sign = 0; sign < 2; ++sign )
        pieces[n].interval = 0, pieces[n].care[0] = 0xffffffffu, pieces[n].bits[0] = sign ? 0x80000000u : 0, pieces[n].care[1] = 0xffffffffu, pieces[n++].bits[1] = 0;
      return n;
    case 28:
      for ( sign = 0; sign < 2; ++sign )
      {
        unsigned int s = sign ? 0x80000000u : 0;
        pieces[n].interval = 0, pieces[n].care[0] = 0xffffffffu, pieces[n].bits[0] = s, pieces[n].care[1] = 0xffffffffu, pieces[n++].bits[1] = 0;
        pieces[n].interval = 0, pieces[n].care[0] = 0xffffffffu, pieces[n].bits[0] = s | 0x7ff00000u, pieces[n].care[1] = 0xffffffffu, pieces[n++].bits[1] = 0;
        pieces[n].interval = 2, pieces[n].exponent_low = 897, pieces[n].exponent_high = 1150, pieces[n].care[0] = 0x80000000u, pieces[n].bits[0] = s;
        pieces[n].care[1] = 0x1fffffffu, pieces[n++].bits[1] = 0;
      }
      return n;
    case 29:
      return *complement = !*complement, 0;
    case 30:
      pieces[n].interval = 0, pieces[n].care[0] = 0xffffffffu, pieces[n].bits[0] = 0x3ff00000u, pieces[n].care[1] = 0xffffffffu, pieces[n++].bits[1] = 0;
      return n;
  }
  return -1;
}
