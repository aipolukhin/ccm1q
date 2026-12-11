/* Inverse of hex_text_slot_c (0047208f), from its code: hex_byte_text into the buffer at 004b98e8
   (its value).  So the number by inv_hex_byte_text of the buffer's text. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_hex_text_slot_c(const char *text, unsigned int *number)
{
  return inv_hex_byte_text(text, number) == (int)strlen(text) ? 1 : 0;
}
