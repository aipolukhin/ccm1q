/* Inverse of warning_class_enabled (00493740), from its code: 1 when the message's first
   byte is not 0, below 32 as a signed char, and its bit (1 << byte; x86 shifts by the
   count mod 32, PLATFORM) is in enabled_warning_classes.  So the first bytes giving 1 are
   1..31 and 128..255 whose bit (byte & 31) the mask has: the mask. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int enabled_warning_classes_inverse __asm__("DAT_004b58c0");

unsigned int inv_warning_class_enabled(void)
{
  return (unsigned int)enabled_warning_classes_inverse;
}

int inv_warning_class_enabled_first_byte(unsigned int mask, int value, int byte)
{
  int one = byte != 0 && (signed char)byte < 32 && (mask >> (byte & 31) & 1);
  return one == (value != 0);
}
