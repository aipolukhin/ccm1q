/* Inverse of pragma_srcdiff (0041938f), from its code: scan_signed_decimal into
   listing_line_offset (its scans and the value's read: inv_scan_signed_decimal_member); a
   code other than a number (60) the message "invalid #pragma srcdiff" and that code; then a
   token in mode 2: the line end (55) its value, another the message and its code.  So the
   trace (the decimal's records, the end's scan) and the value are a member when the code run
   on them gives them, the offset now the number read (inv_pragma_srcdiff_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern int listing_line_offset_srcdiff __asm__("DAT_004a3a44");
int inv_pragma_srcdiff_member(int value, const InvDriverCall *calls, int count)
{
  int prefix = 1, written = 0;
  unsigned int word = 0;
  short code;
  if ( count < 1 || calls[0].kind != INV_DRIVER_SCAN_TOKEN )
    return 0;
  code = (short)calls[0].value;
  if ( code == 60 )
    prefix = 2;
  else if ( code == 3 || code == 4 )
    prefix = count > 1 && calls[1].kind == INV_DRIVER_SCAN_TOKEN && (short)calls[1].value == 60 ? 3 : 2;
  if ( prefix > count )
    return 0;
  code = (short)calls[prefix - 1].kind == INV_DRIVER_DECIMAL ? 60 : (short)calls[prefix - 1].value;
  if ( !inv_scan_signed_decimal_member(code, calls, prefix, &written, &word) )
    return 0;
  if ( code != 60 )   /* (the message; the decimal's code) */
    return count == prefix && (short)value == code;
  if ( (int)word != listing_line_offset_srcdiff || count != prefix + 1 || calls[prefix].kind != INV_DRIVER_SCAN_TOKEN || calls[prefix].b != 2 )
    return 0;
  return (short)value == (short)calls[prefix].value;   /* (55 the line end; another: the message and its code) */
}
