/* Inverse of drive_letter_number (00490660), from its code: an empty string 0; the first
   byte lowered (ascii_lower) and found in the alphabet (strchr) with ':' next, and with
   the flag nothing after, its number (1..26); else 0.  The state is not changed, so the
   value is read by the same rule (inv_drive_letter_number_holds: 1 when it is the call's,
   0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char alphabet_drive[] __asm__("s_abcdefghijklmnopqrstuvwxyz_004b5850");
int inv_drive_letter_number_holds(const char *path, int whole, int value)
{
  const char *at;
  int c;
  if ( !*path )
    return value == 0;
  c = path[0];
  at = strchr(alphabet_drive, c >= 65 && c <= 90 ? c + 32 : c);
  if ( !at || path[1] != ':' || (whole && path[2]) )
    return value == 0;
  return value == (int)(at - alphabet_drive) + 1;
}
