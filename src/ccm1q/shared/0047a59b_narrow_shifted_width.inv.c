/* Inverse of narrow_shifted_width (0047a59b), from its code: the number shifted down (a
   logical shift by the count, mod 32 as the machine's); 8 when DAT_004ae824 is set, the
   width above 8 and it fits 8 bits (fits_unsigned: no bit outside inv_fits_unsigned's
   mask); else 16 when DAT_004ae828 is set, the width above 16 and it fits 16 bits; else the
   width.  So the value gives the family: 8 (that test), 16 (not the first, the second), or
   the width itself otherwise (inv_narrow_shifted_width_holds: 1 when the arguments give
   the value, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char narrow_8_allowed __asm__("DAT_004ae824");
extern char narrow_16_allowed __asm__("DAT_004ae828");
int inv_narrow_shifted_width_holds(unsigned int number, int width, int shift, int value)
{
  unsigned int shifted = shift ? number >> (shift & 31) : number;
  int fits_8 = narrow_8_allowed && width > 8 && !(shifted & ~inv_fits_unsigned(8));
  int fits_16 = !fits_8 && narrow_16_allowed && width > 16 && !(shifted & ~inv_fits_unsigned(16));
  return value == (fits_8 ? 8 : fits_16 ? 16 : width);
}
