#include "compiler_abi.h"
#include "listing_text.h"

extern char third_hex_text_buffer[24];
char *hex_text_slot_c(int number)
{
  return hex_byte_text(third_hex_text_buffer, number);
}
