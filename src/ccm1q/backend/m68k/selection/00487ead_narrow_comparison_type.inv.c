/* Inverse of narrow_comparison_type (00487ead), from its code: the kind byte's width v10
   (ccm_type_widths of its low nibble); for the constant a2 (negative: unsigned-marked a3
   too large for unsigned, else for signed) and the other operand's kind a4 (width v6) the
   warnings "signed"/"unsigned" out of range; then from a4's kind on (2, 3, 4, then stop)
   the first kind narrower than v10 (a wider or equal one stops: unchanged) that holds the
   constant: signed (fits_signed) for a signed a4 or one wider than v6 — the byte becomes
   that kind; unsigned (fits_unsigned) for an unsigned a4 — the kind | 0x20.  The value is
   the low byte of the code's last result word.  The byte before is read only through v10:
   for each of the table's widths the code's walk gives the byte and value after; the
   byte before is then any of a width giving the byte after (when the walk sets it: high
   bits any) or the byte itself (unchanged).  *nibbles the low nibbles of the set case
   (any high bits), *unchanged the byte itself; *warnings the reports (1 signed, 2
   unsigned: a2, a3, a4 alone give them).  1 when some byte gives it, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short ccm_type_widths_narrow[16] __asm__("DAT_004bdb80");
extern int __cdecl fits_unsigned_narrow(int number, int width) __asm__("FUN_0048f5b0");
extern int __cdecl fits_signed_narrow(int number, int width) __asm__("FUN_0048f5e1");

/* the code with v10 = w: the byte after (-1 unchanged), the value's low byte */
static int walk(int w, int a2, int a3, int a4, int *value)
{
  int v8 = a2 < 0 && !a3, v9 = a2 < 0 && a3, v6 = ccm_type_widths_narrow[a4 & 15], v11 = a4 & 15, v4 = a4 & 15, v7;
  while ( v11 )
  {
    v7 = ccm_type_widths_narrow[v11];
    v4 = (v4 & ~0xff) | (w & 0xff);
    if ( v7 >= w )
      break;
    if ( !v8 && (v4 = fits_signed_narrow(a2, 8 * v7)) )
    {
      if ( !(a4 & 0x20) )
        return *value = v11 & 0xff, v11;
      v4 = (v4 & ~0xff) | (v6 & 0xff);
      if ( v7 > v6 )
        return *value = v11 & 0xff, v11;
    }
    if ( !v9 && (v4 = fits_unsigned_narrow(a2, 8 * v7)) && (a4 & 0x20) )
      return *value = (v11 | 0x20) & 0xff, v11 | 0x20;
    v11 = v11 == 2 ? 3 : v11 == 3 ? 4 : 0;
  }
  *value = v4 & 0xff;
  return -1;
}

int inv_narrow_comparison_type(unsigned char after, int a2, int a3, int a4, int value, unsigned int *nibbles, int *unchanged, int *warnings)
{
  int v6 = ccm_type_widths_narrow[a4 & 15], n, got, byte;
  *nibbles = 0, *unchanged = 0;
  *warnings = (!(a4 & 0x20) && ((a2 < 0 && !a3) || !fits_signed_narrow(a2, 8 * v6))) | ((a4 & 0x20) && ((a2 < 0 && a3) || !fits_unsigned_narrow(a2, 8 * v6))) << 1;
  for ( n = 0; n < 16; ++n )   /* (each nibble's width: the table read as the code reads it) */
  {
    byte = walk(ccm_type_widths_narrow[n], a2, a3, a4, &got);
    if ( got != (value & 0xff) )
      continue;
    if ( byte >= 0 && byte == after )
      *nibbles |= 1u << n;
    if ( byte < 0 && n == (after & 15) )
      *unchanged = 1;
  }
  return *nibbles || *unchanged;
}
