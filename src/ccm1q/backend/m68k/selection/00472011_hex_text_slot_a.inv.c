/* Inverse of hex_text_slot_a (00472011), from its code: hex_byte_text into the buffer at 004b98b8
   (its value).  So the number by inv_hex_byte_text of the buffer's text. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_hex_text_slot_a(const char *text, unsigned int *number)
{
  return inv_hex_byte_text(text, number) == (int)strlen(text) ? 1 : 0;
}
